#include "Actors/InteractableActor.h"
#include "Character/CarpenterCharacter.h"
#include "Kismet/GameplayStatics.h"

AInteractableActor::AInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	InteractableMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("InteractableMesh"));
	InteractableMesh->SetupAttachment(SceneRoot);

	InteractionText = FText::FromString(TEXT("Interact"));
}

bool AInteractableActor::CanInteract(const ACarpenterCharacter* InteractingCharacter) const
{
	return bIsEnabled && IsValid(InteractingCharacter);
}

void AInteractableActor::PlayInteractSound()
{
	if (InteractSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, InteractSound, GetActorLocation());
	}
}
