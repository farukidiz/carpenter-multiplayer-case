#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CustomerAnimInstance.generated.h"


UCLASS()
class CARPENTER_API UCustomerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly)
	class ACustomerActor* CustomerActor;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	class UCharacterMovementComponent* CustomerCharacterMovement;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	double GroundSpeed;
	
};
