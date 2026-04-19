#include "Character/Anim/CarpenterAnimInstance.h"
#include "Character/CarpenterCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UCarpenterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	CarpenterCharacter = Cast<ACarpenterCharacter>(TryGetPawnOwner());
	if (CarpenterCharacter)
	{
		CarpenterCharacterMovement = CarpenterCharacter->GetCharacterMovement();
	}
}

void UCarpenterAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);

	if (!CarpenterCharacter || !CarpenterCharacterMovement)
	{
		return;
	}

	GroundSpeed = UKismetMathLibrary::VSizeXY(CarpenterCharacterMovement->Velocity);
	bIsCarrying = CarpenterCharacter->IsCarryingItem();
}
