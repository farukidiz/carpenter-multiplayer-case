#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SharedBudget.generated.h"


UCLASS()
class CARPENTER_API USharedBudget : public UUserWidget
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateText(int32 NewBudget);
	
};
