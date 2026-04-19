#pragma once

#include "CoreMinimal.h"
#include "Actors/InteractableActor.h"
#include "PaintingBox.generated.h"

enum class EItemColorState : uint8;

UCLASS()
class CARPENTER_API APaintingBox : public AInteractableActor
{
	GENERATED_BODY()

	APaintingBox();
	virtual void Interact(ACarpenterCharacter* InteractingCharacter) override;
	virtual bool CanInteract(const ACarpenterCharacter* InteractingCharacter) const override;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Paint")
	EItemColorState ColorToApply;
	
};
