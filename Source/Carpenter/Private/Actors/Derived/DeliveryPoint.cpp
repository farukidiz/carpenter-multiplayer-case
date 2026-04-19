#include "Actors/Derived/DeliveryPoint.h"
#include "Components/SphereComponent.h"
#include "Admin/CustomerManager.h"
#include "Character/CarpenterCharacter.h"
#include "Character/CustomerActor.h"
#include "Actors/Derived/PickupItem.h"
#include "Character/CustomerTypes.h"
#include "Admin/CarpenterGameState.h"

ADeliveryPoint::ADeliveryPoint()
{
	bReplicates = true;

	DeliverySphere = CreateDefaultSubobject<USphereComponent>(TEXT("DeliverySphere"));
	DeliverySphere->SetupAttachment(SceneRoot);
	DeliverySphere->SetSphereRadius(100.f);
	DeliverySphere->SetCollisionObjectType(ECC_WorldDynamic);
	DeliverySphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DeliverySphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	DeliverySphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	if (InteractableMesh)
	{
		InteractableMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		InteractableMesh->SetVisibility(false);
	}
}

void ADeliveryPoint::Interact(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter) || !IsValid(CustomerManager))
	{
		return;
	}

	ACustomerActor* ActiveCustomer = CustomerManager->GetActiveCustomer();
	APickupItem* DeliveredItem = InteractingCharacter->GetCurrentCarriedItem();
	if (!IsValid(ActiveCustomer) || !IsValid(DeliveredItem))
	{
		return;
	}

	const int32 Reward = CalculateReward(DeliveredItem, ActiveCustomer->GetCurrentRequestData());
	ResolveDelivery(InteractingCharacter, DeliveredItem, Reward);
}

bool ADeliveryPoint::CanInteract(const ACarpenterCharacter* InteractingCharacter) const
{
	if (!Super::CanInteract(InteractingCharacter) || !InteractingCharacter->IsCarryingItem() || !IsValid(CustomerManager))
	{
		return false;
	}

	const ACustomerActor* ActiveCustomer = CustomerManager->GetActiveCustomer();
	return IsValid(ActiveCustomer) && ActiveCustomer->IsOrdering();
}

bool ADeliveryPoint::CheckShapeState(const APickupItem* DeliveredItem, const FCustomerRequestData& RequestData) const
{
	return IsValid(DeliveredItem) && DeliveredItem->GetShapeState() == RequestData.ShapeState;
}

bool ADeliveryPoint::CheckColorState(const APickupItem* DeliveredItem, const FCustomerRequestData& RequestData) const
{
	return IsValid(DeliveredItem) && DeliveredItem->GetColorState() == RequestData.ColorState;
}

int32 ADeliveryPoint::CalculateReward(const APickupItem* DeliveredItem, const FCustomerRequestData& RequestData) const
{
	if (!CheckShapeState(DeliveredItem, RequestData))
	{
		return 0;
	}

	return CheckColorState(DeliveredItem, RequestData) ? FullReward : FullReward / 2;
}

void ADeliveryPoint::ResolveDelivery(ACarpenterCharacter* InteractingCharacter, APickupItem* DeliveredItem, int32 Reward)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter) || !IsValid(DeliveredItem) || !IsValid(CustomerManager))
	{
		return;
	}

	APickupItem* RemovedItem = InteractingCharacter->RemoveCurrentCarriedItem();
	if (!IsValid(RemovedItem))
	{
		return;
	}

	UpdateSharedBudget(Reward);
	RemovedItem->Destroy();
	CustomerManager->HandleCustomerServed();
}

void ADeliveryPoint::UpdateSharedBudget(int32 Reward)
{
	if (!HasAuthority() || Reward <= 0)
	{
		return;
	}

	ACarpenterGameState* CarpenterGameState = GetWorld() ? GetWorld()->GetGameState<ACarpenterGameState>() : nullptr;
	if (IsValid(CarpenterGameState))
	{
		CarpenterGameState->AddToSharedBudget(Reward);
	}
}
