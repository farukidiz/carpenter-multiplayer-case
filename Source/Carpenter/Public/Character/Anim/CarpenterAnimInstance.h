#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CarpenterAnimInstance.generated.h"

UCLASS()
class CARPENTER_API UCarpenterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly)
	class ACarpenterCharacter* CarpenterCharacter;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	class UCharacterMovementComponent* CarpenterCharacterMovement;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	double GroundSpeed;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	bool bIsCarrying;
	
};
