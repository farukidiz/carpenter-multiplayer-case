#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "CustomerAIController.generated.h"


UCLASS()
class CARPENTER_API ACustomerAIController : public AAIController
{
	GENERATED_BODY()

	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;
	
};
