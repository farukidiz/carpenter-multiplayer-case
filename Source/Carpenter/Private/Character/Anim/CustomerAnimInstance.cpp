#include "Character/Anim/CustomerAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Character/CustomerActor.h"

void UCustomerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	CustomerActor = Cast<ACustomerActor>(TryGetPawnOwner());
	if (CustomerActor)
	{
		CustomerCharacterMovement = CustomerActor->GetCharacterMovement();
	}
}

void UCustomerAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);

	if (!CustomerActor || !CustomerCharacterMovement)
	{
		return;
	}

	GroundSpeed = UKismetMathLibrary::VSizeXY(CustomerCharacterMovement->Velocity);
}
