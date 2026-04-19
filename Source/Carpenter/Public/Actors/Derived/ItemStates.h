#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class EItemShapeState : uint8
{
	EISS_None,
	EISS_Cube,
	EISS_Sphere,
	EISS_Cylinder
};

UENUM(BlueprintType)
enum class EItemColorState : uint8
{
	EICS_None,
	EICS_Red,
	EICS_Blue,
	EICS_Green,
	EICS_Yellow
};