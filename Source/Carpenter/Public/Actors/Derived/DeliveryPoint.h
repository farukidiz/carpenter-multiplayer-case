#pragma once

#include "CoreMinimal.h"
#include "Actors/InteractableActor.h"
#include "DeliveryPoint.generated.h"

class USphereComponent;
class ACarpenterCharacter;
class APickupItem;
class ACustomerActor;
class ACustomerManager;

struct FCustomerRequestData;

UCLASS()
class CARPENTER_API ADeliveryPoint : public AInteractableActor
{
	GENERATED_BODY()

public:

	ADeliveryPoint();

	virtual void Interact(ACarpenterCharacter* InteractingCharacter) override;
	virtual bool CanInteract(const ACarpenterCharacter* InteractingCharacter) const override;

protected:
	bool CheckShapeState(const APickupItem* DeliveredItem, const FCustomerRequestData& RequestData) const;
	bool CheckColorState(const APickupItem* DeliveredItem, const FCustomerRequestData& RequestData) const;
	int32 CalculateReward(const APickupItem* DeliveredItem, const FCustomerRequestData& RequestData) const;
	void ResolveDelivery(ACarpenterCharacter* InteractingCharacter, APickupItem* DeliveredItem, int32 Reward);
	void UpdateSharedBudget(int32 Reward);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Delivery")
	TObjectPtr<ACustomerManager> CustomerManager = nullptr;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Delivery")
	TObjectPtr<USphereComponent> DeliverySphere = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Delivery")
	int32 FullReward = 100;
};
