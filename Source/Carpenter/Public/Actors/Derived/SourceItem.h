#pragma once

#include "CoreMinimal.h"
#include "Actors/InteractableActor.h"
#include "SourceItem.generated.h"

class APickupItem;

UCLASS()
class CARPENTER_API ASourceItem : public AInteractableActor
{
	GENERATED_BODY()

public:

	ASourceItem();

	virtual void Interact(ACarpenterCharacter* InteractingCharacter) override;
	virtual bool CanInteract(const ACarpenterCharacter* InteractingCharacter) const override;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Source")
	TSubclassOf<APickupItem> ItemClassToGive;

};
