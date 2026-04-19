#pragma once

#include "CoreMinimal.h"
#include "Actors/InteractableActor.h"
#include "Actors/Derived/ItemStates.h"
#include "PickupItem.generated.h"

USTRUCT(BlueprintType)
struct FShapeVisualData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EItemShapeState ShapeState = EItemShapeState::EISS_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UStaticMesh> Mesh = nullptr;
};

USTRUCT(BlueprintType)
struct FColorVisualData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EItemColorState ColorState = EItemColorState::EICS_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FLinearColor ColorValue = FLinearColor::White;
};

UCLASS()
class CARPENTER_API APickupItem : public AInteractableActor
{
	GENERATED_BODY()

public:

	APickupItem();

	virtual void Interact(ACarpenterCharacter* InteractingCharacter) override;
	virtual bool CanInteract(const ACarpenterCharacter* InteractingCharacter) const override;
	void SetCarriedState(const ACarpenterCharacter* Carrier);
	void SetDroppedState();

	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable)
	void SetShapeState(EItemShapeState NewShapeState);

	UFUNCTION(BlueprintCallable)
	void SetColorState(EItemColorState NewColorState);

	UFUNCTION(BlueprintPure)
	EItemShapeState GetShapeState() const { return ShapeState; }

	UFUNCTION(BlueprintPure)
	EItemColorState GetColorState() const { return ColorState; }

	bool IsShaped() const { return ShapeState != EItemShapeState::EISS_None; }

protected:

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	TArray<FShapeVisualData> ShapeVisuals;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	TArray<FColorVisualData> ColorVisuals;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Visual")
	FName ColorParameterName = TEXT("Color");

	UPROPERTY(ReplicatedUsing = OnRep_ShapeState, VisibleInstanceOnly, BlueprintReadOnly, Category = "Item|State")
	EItemShapeState ShapeState = EItemShapeState::EISS_None;

	UPROPERTY(ReplicatedUsing = OnRep_ColorState, VisibleInstanceOnly, BlueprintReadOnly, Category = "Item|State")
	EItemColorState ColorState = EItemColorState::EICS_None;

	UFUNCTION()
	void OnRep_ShapeState();

	UFUNCTION()
	void OnRep_ColorState();

	void ApplyShapeVisual();
	void ApplyColorVisual();

	UStaticMesh* FindMeshForShape(EItemShapeState InShapeState) const;
	bool FindColorValue(EItemColorState InColorState, FLinearColor& OutColor) const;

	
};
