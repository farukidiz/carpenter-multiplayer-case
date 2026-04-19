#include "Character/CustomerAIController.h"
#include "Character/CustomerActor.h"
#include "Navigation/PathFollowingComponent.h"

void ACustomerAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	Super::OnMoveCompleted(RequestID, Result);

	if (!Result.IsSuccess())
	{
		return;
	}

	ACustomerActor* CustomerActor = Cast<ACustomerActor>(GetPawn());
	if (!CustomerActor)
	{
		return;
	}

	CustomerActor->HandleMoveCompleted();
}
