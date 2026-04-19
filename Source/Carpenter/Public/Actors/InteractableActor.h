#pragma once


#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableActor.generated.h"

class ACarpenterCharacter;

UCLASS()
class CARPENTER_API AInteractableActor : public AActor
{

	GENERATED_BODY()

public:	

	AInteractableActor();

	virtual void Interact(ACarpenterCharacter* InteractingCharacter) PURE_VIRTUAL(AInteractableActor::Interact, );
	virtual bool CanInteract(const ACarpenterCharacter* InteractingCharacter) const;

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	FText GetInteractionText() const { return InteractionText; }

protected:

	void PlayInteractSound();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> InteractableMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	FText InteractionText;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	TObjectPtr<USoundBase> InteractSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	bool bIsEnabled = true;

};
