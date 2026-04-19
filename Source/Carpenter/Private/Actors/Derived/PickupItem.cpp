#include "Actors/Derived/PickupItem.h"
#include "Character/CarpenterCharacter.h"
#include "Net/UnrealNetwork.h"

APickupItem::APickupItem()
{
	bReplicates = true;
	SetReplicateMovement(true);
}

void APickupItem::BeginPlay()
{
	Super::BeginPlay();
	ApplyShapeVisual();
	ApplyColorVisual();
}

void APickupItem::ApplyShapeVisual()
{
	if (UStaticMesh* Mesh = FindMeshForShape(ShapeState))
	{
		InteractableMesh->SetStaticMesh(Mesh);
	}
}

void APickupItem::ApplyColorVisual()
{
	FLinearColor FoundColor;
	if (!FindColorValue(ColorState, FoundColor))
	{
		return;
	}

	if (UMaterialInstanceDynamic* MID = InteractableMesh->CreateAndSetMaterialInstanceDynamic(0))
	{
		MID->SetVectorParameterValue(ColorParameterName, FoundColor);
	}
}

void APickupItem::OnRep_ShapeState()
{
	ApplyShapeVisual();
}

void APickupItem::OnRep_ColorState()
{
	ApplyColorVisual();
	PlayInteractSound();
}

void APickupItem::SetShapeState(EItemShapeState NewShapeState)
{
	if (!HasAuthority())
	{
		return;
	}

	ShapeState = NewShapeState;
	OnRep_ShapeState();
}

void APickupItem::SetColorState(EItemColorState NewColorState)
{
	if (!HasAuthority() || ColorState == NewColorState)
	{
		return;
	}

	ColorState = NewColorState;
	OnRep_ColorState();
}

UStaticMesh* APickupItem::FindMeshForShape(EItemShapeState InShapeState) const
{
	for (const FShapeVisualData& Entry : ShapeVisuals)
	{
		if (Entry.ShapeState == InShapeState)
		{
			return Entry.Mesh;
		}
	}

	return nullptr;
}

bool APickupItem::FindColorValue(EItemColorState InColorState, FLinearColor& OutColor) const
{
	for (const FColorVisualData& Entry : ColorVisuals)
	{
		if (Entry.ColorState == InColorState)
		{
			OutColor = Entry.ColorValue;
			return true;
		}
	}

	return false;
}

void APickupItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APickupItem, ShapeState);
	DOREPLIFETIME(APickupItem, ColorState);
}

void APickupItem::Interact(ACarpenterCharacter* InteractingCharacter)
{
	if (HasAuthority() && IsValid(InteractingCharacter))
	{
		InteractingCharacter->TryReceiveItem(this);
	}
}

bool APickupItem::CanInteract(const ACarpenterCharacter* InteractingCharacter) const
{
	return Super::CanInteract(InteractingCharacter) && !InteractingCharacter->IsCarryingItem();
}

void APickupItem::SetCarriedState(const ACarpenterCharacter* Carrier)
{
	if (!IsValid(Carrier))
	{
		return;
	}

	AttachToComponent(
		Carrier->GetMesh(),
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		Carrier->GetSocketName());

	if (InteractableMesh)
	{
		InteractableMesh->SetSimulatePhysics(false);
		InteractableMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void APickupItem::SetDroppedState()
{
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	if (InteractableMesh)
	{
		InteractableMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		InteractableMesh->SetSimulatePhysics(false);
	}
}
