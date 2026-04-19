#include "Actors/Derived/CarvingMachine.h"
#include "Actors/Derived/PickupItem.h"
#include "Character/CarpenterCharacter.h"
#include "Character/CarpenterCharacterTypes.h"
#include "Widget/MachineWidget.h"
#include "Components/WidgetComponent.h"
#include "Net/UnrealNetwork.h"

ACarvingMachine::ACarvingMachine()
{
	bReplicates = true;

	MachineWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("MachineWidgetComponent"));
	MachineWidgetComponent->SetupAttachment(SceneRoot);
	MachineWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 120.f));
	MachineWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	MachineWidgetComponent->SetDrawSize(FVector2D(200.f, 200.f));
}

void ACarvingMachine::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACarvingMachine, MachineState);
	DOREPLIFETIME(ACarvingMachine, CurrentSelectionIndex);
}

void ACarvingMachine::Interact(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter))
	{
		return;
	}

	switch (MachineState)
	{
	case ECarvingMachineState::ECMS_Unoccupied:
		TryBeginSelection(InteractingCharacter);
		break;

	case ECarvingMachineState::ECMS_Selecting:
		TryCompleteSelection(InteractingCharacter);
		break;

	case ECarvingMachineState::ECMS_ProductReady:
		TryGiveOutputToCharacter(InteractingCharacter);
		break;

	default:
		break;
	}
}

bool ACarvingMachine::CanInteract(const ACarpenterCharacter* InteractingCharacter) const
{
	if (!Super::CanInteract(InteractingCharacter) || !CanBeControlledBy(InteractingCharacter))
	{
		return false;
	}

	switch (MachineState)
	{
	case ECarvingMachineState::ECMS_Unoccupied:
		return InteractingCharacter->IsCarryingItem() && !InteractingCharacter->IsCarryingShapedItem();

	case ECarvingMachineState::ECMS_Selecting:
		return IsCurrentUser(InteractingCharacter) && InteractingCharacter->IsCarryingItem() && HasValidSelection();

	case ECarvingMachineState::ECMS_ProductReady:
		return IsCurrentUser(InteractingCharacter) && !InteractingCharacter->IsCarryingItem() && IsValid(OutputItem);

	default:
		return false;
	}
}

bool ACarvingMachine::CanBeControlledBy(const ACarpenterCharacter* Character) const
{
	if (!IsValid(Character))
	{
		return false;
	}

	return MachineState == ECarvingMachineState::ECMS_Unoccupied || CurrentUser == Character;
}

bool ACarvingMachine::IsCurrentUser(const ACarpenterCharacter* Character) const
{
	return IsValid(Character) && CurrentUser == Character;
}

void ACarvingMachine::ServerHandleSelectionInput(ACarpenterCharacter* InteractingCharacter, float InputAxisValue)
{
	if (!HasAuthority() || !IsCurrentUser(InteractingCharacter) || MachineState != ECarvingMachineState::ECMS_Selecting)
	{
		return;
	}

	const int32 ShapeCount = SelectableOutputShapes.Num();
	if (ShapeCount == 0)
	{
		return;
	}

	if (InputAxisValue > 0.f)
	{
		CurrentSelectionIndex = (CurrentSelectionIndex + 1) % ShapeCount;
	}
	else if (InputAxisValue < 0.f)
	{
		CurrentSelectionIndex = (CurrentSelectionIndex - 1 + ShapeCount) % ShapeCount;
	}
	else
	{
		return;
	}

	PlayInteractSound();
	OnRep_CurrentSelectionIndex();
}

bool ACarvingMachine::TryBeginSelection(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter))
	{
		return false;
	}

	if (MachineState != ECarvingMachineState::ECMS_Unoccupied || !InteractingCharacter->IsCarryingItem() || InteractingCharacter->IsCarryingShapedItem())
	{
		return false;
	}

	if (SelectableOutputShapes.IsEmpty())
	{
		return false;
	}

	CurrentUser = InteractingCharacter;
	CurrentSelectionIndex = 0;
	MachineState = ECarvingMachineState::ECMS_Selecting;
	InteractingCharacter->EnterSelectingState();
	OnRep_MachineState();
	return true;
}

bool ACarvingMachine::TryCompleteSelection(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsCurrentUser(InteractingCharacter))
	{
		return false;
	}

	if (MachineState != ECarvingMachineState::ECMS_Selecting || !HasValidSelection() || !InteractingCharacter->IsCarryingItem())
	{
		return false;
	}

	ConsumeInputItemFromCharacter(InteractingCharacter);
	SpawnSelectedOutput();

	if (!IsValid(OutputItem))
	{
		ResetMachine();
		return false;
	}

	InteractingCharacter->ExitSelectingState();
	PlayInteractSound();

	MachineState = ECarvingMachineState::ECMS_ProductReady;
	OnRep_MachineState();
	return true;
}

bool ACarvingMachine::TryGiveOutputToCharacter(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsCurrentUser(InteractingCharacter))
	{
		return false;
	}

	if (MachineState != ECarvingMachineState::ECMS_ProductReady || !IsValid(OutputItem))
	{
		return false;
	}

	if (!InteractingCharacter->TryReceiveItem(OutputItem))
	{
		return false;
	}

	ResetMachine();
	return true;
}

void ACarvingMachine::ConsumeInputItemFromCharacter(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter))
	{
		return;
	}

	if (APickupItem* InputItem = InteractingCharacter->RemoveCurrentCarriedItem())
	{
		InputItem->Destroy();
	}
}

void ACarvingMachine::SpawnSelectedOutput()
{
	if (!HasAuthority() || !OutputItemClass || !HasValidSelection())
	{
		return;
	}

	const FVector SpawnLocation = GetActorLocation() + OutputSpawnOffset;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	APickupItem* SpawnedItem = GetWorld()->SpawnActor<APickupItem>(
		OutputItemClass,
		SpawnLocation,
		GetActorRotation(),
		SpawnParams);

	if (!SpawnedItem)
	{
		return;
	}

	SpawnedItem->SetShapeState(GetSelectedShapeState());
	SpawnedItem->SetColorState(EItemColorState::EICS_None);
	OutputItem = SpawnedItem;
}

void ACarvingMachine::ResetMachine()
{
	if (CurrentUser)
	{
		CurrentUser->ExitSelectingState();
	}

	MachineState = ECarvingMachineState::ECMS_Unoccupied;
	CurrentUser = nullptr;
	OutputItem = nullptr;
	CurrentSelectionIndex = 0;

	UpdateMachineWidgetState();
	OnRep_MachineState();
}

bool ACarvingMachine::HasValidSelection() const
{
	return SelectableOutputShapes.IsValidIndex(CurrentSelectionIndex);
}

EItemShapeState ACarvingMachine::GetSelectedShapeState() const
{
	return HasValidSelection()
		? SelectableOutputShapes[CurrentSelectionIndex]
		: EItemShapeState::EISS_None;
}

void ACarvingMachine::OnRep_MachineState()
{
	UpdateMachineWidgetState();

	if (MachineState == ECarvingMachineState::ECMS_Selecting)
	{
		PlayInteractSound();
	}
}

void ACarvingMachine::OnRep_CurrentSelectionIndex()
{
	UpdateMachineWidgetState();

	if (!HasAuthority() && MachineState == ECarvingMachineState::ECMS_Selecting)
	{
		PlayInteractSound();
	}
}

void ACarvingMachine::UpdateMachineWidgetState()
{
	if (!MachineWidgetComponent)
	{
		return;
	}

	UMachineWidget* MachineWidget = Cast<UMachineWidget>(MachineWidgetComponent->GetUserWidgetObject());
	if (!MachineWidget)
	{
		return;
	}

	MachineWidget->UpdateSelectionWidget(MachineState == ECarvingMachineState::ECMS_Selecting, CurrentSelectionIndex);
}
