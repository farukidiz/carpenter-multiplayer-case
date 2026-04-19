#include "Admin/CarpenterGameState.h"
#include "Net/UnrealNetwork.h"

ACarpenterGameState::ACarpenterGameState()
{
}

void ACarpenterGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ACarpenterGameState, SharedBudget);
}

void ACarpenterGameState::AddToSharedBudget(int32 Amount)
{
	if (!HasAuthority() || Amount <= 0)
	{
		return;
	}

	SharedBudget += Amount;
	OnSharedBudgetChanged.Broadcast(SharedBudget);
}

void ACarpenterGameState::OnRep_SharedBudget()
{
	OnSharedBudgetChanged.Broadcast(SharedBudget);
}
