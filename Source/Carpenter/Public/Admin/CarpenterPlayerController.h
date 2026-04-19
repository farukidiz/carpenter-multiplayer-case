#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CarpenterPlayerController.generated.h"

class USharedBudget;
class ACarpenterGameState;

UCLASS()
class CARPENTER_API ACarpenterPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void HandleSharedBudgetChanged(int32 NewBudget);

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<USharedBudget> SharedBudgetWidgetClass;

	UPROPERTY()
	TObjectPtr<USharedBudget> SharedBudgetWidget;

	UPROPERTY()
	TObjectPtr<ACarpenterGameState> CachedCarpenterGameState;
	
};
