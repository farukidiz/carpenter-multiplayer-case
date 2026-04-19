#include "Character/CustomerActor.h"
#include "Admin/CustomerManager.h"
#include "Components/WidgetComponent.h"
#include "Widget/MachineWidget.h"
#include "AIController.h"
#include "Engine/TargetPoint.h"
#include "Net/UnrealNetwork.h"

ACustomerActor::ACustomerActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	RequestWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("RequestWidgetComponent"));
	RequestWidgetComponent->SetupAttachment(RootComponent);
	RequestWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 120.f));
	RequestWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	RequestWidgetComponent->SetDrawSize(FVector2D(200.f, 200.f));
}

void ACustomerActor::BeginPlay()
{
	Super::BeginPlay();
	UpdateRequestWidget();
}

void ACustomerActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACustomerActor, CurrentRequestIndex);
	DOREPLIFETIME(ACustomerActor, CurrentCustomerState);
}

void ACustomerActor::InitializeCustomer(ACustomerManager* InCustomerManager, ATargetPoint* InWaitTargetPoint, ATargetPoint* InExitTargetPoint)
{
	if (!HasAuthority())
	{
		return;
	}

	OwningCustomerManager = InCustomerManager;
	WaitTargetPoint = InWaitTargetPoint;
	ExitTargetPoint = InExitTargetPoint;

	SelectRandomRequest();
	SetCustomerState(ECustomerState::ECS_NotOrdering);
	MoveToTargetPoint(WaitTargetPoint);
}

void ACustomerActor::SelectRandomRequest()
{
	if (!HasAuthority() || !CustomerRequestTable)
	{
		return;
	}

	const TArray<FName> RowNames = CustomerRequestTable->GetRowNames();
	if (RowNames.IsEmpty())
	{
		return;
	}

	const int32 RandomIndex = FMath::RandRange(0, RowNames.Num() - 1);
	const FCustomerRequestData* FoundRow = CustomerRequestTable->FindRow<FCustomerRequestData>(RowNames[RandomIndex], TEXT("SelectRandomRequest"));
	if (!FoundRow)
	{
		return;
	}

	CurrentRequestIndex = RandomIndex;
	CurrentRequestData = *FoundRow;
}

void ACustomerActor::OnRep_CustomerState()
{
	UpdateRequestWidget();
}

void ACustomerActor::HandleDeliveryFinished()
{
	if (!HasAuthority())
	{
		return;
	}

	SetCustomerState(ECustomerState::ECS_NotOrdering);
	MoveToTargetPoint(ExitTargetPoint);
}

void ACustomerActor::HandleMoveCompleted()
{
	if (!HasAuthority() || !CurrentMoveTarget)
	{
		return;
	}

	if (CurrentMoveTarget == WaitTargetPoint)
	{
		SetCustomerState(ECustomerState::ECS_Ordering);
		return;
	}

	if (CurrentMoveTarget == ExitTargetPoint)
	{
		NotifyManagerExitCompleted();
		Destroy();
	}
}

void ACustomerActor::SetCustomerState(ECustomerState NewState)
{
	if (!HasAuthority() || CurrentCustomerState == NewState)
	{
		return;
	}

	CurrentCustomerState = NewState;
	OnRep_CustomerState();
}

void ACustomerActor::UpdateRequestWidget()
{
	if (!RequestWidgetComponent)
	{
		return;
	}

	UMachineWidget* MachineWidget = Cast<UMachineWidget>(RequestWidgetComponent->GetUserWidgetObject());
	if (!MachineWidget)
	{
		return;
	}

	const int32 WidgetIndex = CurrentRequestIndex < 0 ? 0 : CurrentRequestIndex;
	MachineWidget->UpdateSelectionWidget(CurrentCustomerState == ECustomerState::ECS_Ordering, WidgetIndex);
}

void ACustomerActor::MoveToTargetPoint(ATargetPoint* TargetPoint)
{
	if (!HasAuthority() || !TargetPoint)
	{
		return;
	}

	CurrentMoveTarget = TargetPoint;

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToActor(TargetPoint, 50.f);
	}
}

void ACustomerActor::NotifyManagerExitCompleted()
{
	if (HasAuthority() && OwningCustomerManager)
	{
		OwningCustomerManager->HandleCustomerExitFinished(this);
	}
}
