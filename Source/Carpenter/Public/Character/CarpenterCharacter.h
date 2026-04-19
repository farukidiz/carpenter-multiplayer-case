#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CarpenterCharacter.generated.h"

class AInteractableActor;
class APickupItem;
class USpringArmComponent;
class UCameraComponent;
class USphereComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

enum class ECarpenterCharacterState : uint8;

UCLASS()
class CARPENTER_API ACarpenterCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	ACarpenterCharacter();

	bool IsCarryingItem() const;
	bool IsCarryingShapedItem() const;
	bool TryReceiveItem(APickupItem* Item);
	FName GetSocketName() const { return HandSocketName; }
	APickupItem* GetCurrentCarriedItem() const { return CurrentCarriedItem; }
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	bool IsSelecting() const;
	void EnterSelectingState();
	void ExitSelectingState();

	APickupItem* RemoveCurrentCarriedItem();

	UFUNCTION(Client, Reliable)
	void ClientPlayPickupSound();

protected:

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void Move(const FInputActionValue& Value);


	void HandleInteractInput();
	void HandleWorldMovement(const FVector2D& MovementVector);

	UFUNCTION(Server, Reliable)
	void HandleSelectionInput(const FVector2D& MovementVector);

	UFUNCTION(Server, Reliable)
	void ServerInteract(AInteractableActor* TargetActor);

	UFUNCTION(Server, Reliable)
	void ServerDropCurrentItem();

	UFUNCTION()
	void OnInteractionSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnInteractionSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnRep_CurrentCarriedItem(APickupItem* PreviousCarriedItem);

private:

	void SetCarriedItem(APickupItem* NewItem);
	void ClearCarriedItem();
	void DropCurrentItem();
	void UpdateCharacterState();
	bool CheckPickable(APickupItem* Item);
	void StopSelection();
	void PlayPickupSound();

public:
protected:

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* MappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Interaction")
	TObjectPtr<AInteractableActor> CurrentInteractableActor;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentCarriedItem)
	TObjectPtr<APickupItem> CurrentCarriedItem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	TObjectPtr<USphereComponent> InteractionSphere;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction")
	FName HandSocketName = TEXT("HandSocket");

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	TObjectPtr<USoundBase> PickupSound;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "State")
	ECarpenterCharacterState CurrentCharacterState;

private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	bool bSelectionInput = false;

};
