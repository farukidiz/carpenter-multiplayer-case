#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class ECarpenterCharacterState : uint8
{
	ECS_Normal		UMETA(DisplayName = "Normal"),
	ECS_Carrying	UMETA(DisplayName = "Carrying"),
	ECS_Selecting	UMETA(DisplayName = "Selecting")
};
