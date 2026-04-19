#pragma once

#include "CoreMinimal.h"
#include "Actors/InteractableActor.h"
#include "CarvingMachine.generated.h"

class ACarpenterCharacter;
class APickupItem;
class UWidgetComponent;
class UMachineWidget;

enum class EItemShapeState : uint8;


UENUM(BlueprintType)
enum class ECarvingMachineState : uint8
{
	ECMS_Unoccupied		UMETA(DisplayName = "Unoccupied"),
	ECMS_Selecting		UMETA(DisplayName = "Selecting"),
	ECMS_ProductReady	UMETA(DisplayName = "Product Ready")
};

UCLASS()
class CARPENTER_API ACarvingMachine : public AInteractableActor
{
	GENERATED_BODY()

public:
	ACarvingMachine();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void Interact(ACarpenterCharacter* InteractingCharacter) override;
	virtual bool CanInteract(const ACarpenterCharacter* InteractingCharacter) const override;

	bool CanBeControlledBy(const ACarpenterCharacter* Character) const;
	bool IsCurrentUser(const ACarpenterCharacter* Character) const;

	void ServerHandleSelectionInput(ACarpenterCharacter* InteractingCharacter, float InputAxisValue);

protected:
	UFUNCTION()
	void OnRep_MachineState();

	UFUNCTION()
	void OnRep_CurrentSelectionIndex();

	bool TryBeginSelection(ACarpenterCharacter* InteractingCharacter);
	bool TryCompleteSelection(ACarpenterCharacter* InteractingCharacter);
	bool TryGiveOutputToCharacter(ACarpenterCharacter* InteractingCharacter);

	void ConsumeInputItemFromCharacter(ACarpenterCharacter* InteractingCharacter);
	void SpawnSelectedOutput();
	void ResetMachine();

	bool HasValidSelection() const;
	EItemShapeState GetSelectedShapeState() const;

	void UpdateMachineWidgetState();

protected:
	UPROPERTY(ReplicatedUsing = OnRep_MachineState, VisibleAnywhere, BlueprintReadOnly, Category = "Machine")
	ECarvingMachineState MachineState = ECarvingMachineState::ECMS_Unoccupied;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Machine")
	TObjectPtr<ACarpenterCharacter> CurrentUser = nullptr;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentSelectionIndex, VisibleAnywhere, BlueprintReadOnly, Category = "Machine")
	int32 CurrentSelectionIndex = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Machine")
	TObjectPtr<APickupItem> OutputItem = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Machine")
	TArray<EItemShapeState> SelectableOutputShapes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Machine")
	TSubclassOf<APickupItem> OutputItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Machine")
	FVector OutputSpawnOffset = FVector(100.f, 0.f, 50.f);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Machine|UI")
	TObjectPtr<UWidgetComponent> MachineWidgetComponent;
	
};
