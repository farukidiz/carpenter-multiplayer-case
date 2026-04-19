#include "Actors/Derived/SourceItem.h"
#include "Actors/Derived/PickupItem.h"
#include "Character/CarpenterCharacter.h"

ASourceItem::ASourceItem()
{
	bReplicates = true;
}

bool ASourceItem::CanInteract(const ACarpenterCharacter* InteractingCharacter) const
{
	return Super::CanInteract(InteractingCharacter)
		&& ItemClassToGive
		&& !InteractingCharacter->IsCarryingItem();
}

void ASourceItem::Interact(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter) || !ItemClassToGive)
	{
		return;
	}

	APickupItem* SpawnedItem = GetWorld()->SpawnActor<APickupItem>(
		ItemClassToGive,
		GetActorLocation(),
		FRotator::ZeroRotator);

	if (SpawnedItem && !InteractingCharacter->TryReceiveItem(SpawnedItem))
	{
		SpawnedItem->Destroy();
	}
}
