#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CarpenterGameMode.generated.h"

UCLASS()
class CARPENTER_API ACarpenterGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	ACarpenterGameMode();
	
protected:

	void BeginPlay() override;
};
