#include "Actors/Derived/PaintingBox.h"
#include "Actors/Derived/ItemStates.h"
#include "Character/CarpenterCharacter.h"
#include "Actors/Derived/PickupItem.h"

APaintingBox::APaintingBox()
	: ColorToApply(EItemColorState::EICS_None)
{
}

void APaintingBox::Interact(ACarpenterCharacter* InteractingCharacter)
{
	if (!HasAuthority() || !IsValid(InteractingCharacter))
	{
		return;
	}

	if (APickupItem* Item = InteractingCharacter->GetCurrentCarriedItem())
	{
		Item->SetColorState(ColorToApply);
	}
}

bool APaintingBox::CanInteract(const ACarpenterCharacter* InteractingCharacter) const
{
	return Super::CanInteract(InteractingCharacter)
		&& InteractingCharacter->IsCarryingItem()
		&& InteractingCharacter->IsCarryingShapedItem();
}
