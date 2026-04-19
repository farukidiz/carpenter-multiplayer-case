#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CarpenterGameState.generated.h"



DECLARE_MULTICAST_DELEGATE_OneParam(FOnSharedBudgetChanged, int32);

UCLASS()
class CARPENTER_API ACarpenterGameState : public AGameStateBase
{
	GENERATED_BODY()

public:

	ACarpenterGameState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void AddToSharedBudget(int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Game State")
	int32 GetSharedBudget() const { return SharedBudget; }

	FOnSharedBudgetChanged OnSharedBudgetChanged;
protected:

	UFUNCTION()
	void OnRep_SharedBudget();

protected:

	UPROPERTY(ReplicatedUsing = OnRep_SharedBudget, VisibleAnywhere, BlueprintReadOnly, Category = "Game State")
	int32 SharedBudget = 0;
	
};
