#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Actors/Derived/ItemStates.h"
#include "CustomerTypes.generated.h"


class UTexture2D;

UENUM(BlueprintType)
enum class ECustomerState : uint8
{
	ECS_NotOrdering		UMETA(DisplayName = "Not Ordering"),
	ECS_Ordering		UMETA(DisplayName = "Ordering")
};

USTRUCT(BlueprintType)
struct FCustomerRequestData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EItemShapeState ShapeState = EItemShapeState::EISS_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EItemColorState ColorState = EItemColorState::EICS_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UTexture2D> RequestImage = nullptr;

};