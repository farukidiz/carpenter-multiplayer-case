#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/CustomerTypes.h"
#include "CustomerActor.generated.h"

class UDataTable;
class UWidgetComponent;
class ATargetPoint;
class ACustomerManager;

UCLASS()
class CARPENTER_API ACustomerActor : public ACharacter
{
	GENERATED_BODY()

public:
	ACustomerActor();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void InitializeCustomer(ACustomerManager* InCustomerManager, ATargetPoint* InWaitTargetPoint, ATargetPoint* InExitTargetPoint);
	void HandleDeliveryFinished();
	void HandleMoveCompleted();

	const FCustomerRequestData& GetCurrentRequestData() const { return CurrentRequestData; }
	bool IsOrdering() const { return CurrentCustomerState == ECustomerState::ECS_Ordering; }

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnRep_CustomerState();

	void SelectRandomRequest();
	void SetCustomerState(ECustomerState NewState);
	void UpdateRequestWidget();
	void MoveToTargetPoint(ATargetPoint* TargetPoint);
	void NotifyManagerExitCompleted();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<UDataTable> CustomerRequestTable = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	FCustomerRequestData CurrentRequestData;

	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	int32 CurrentRequestIndex = INDEX_NONE;

	UPROPERTY(ReplicatedUsing = OnRep_CustomerState, VisibleAnywhere, BlueprintReadOnly, Category = "Customer")
	ECustomerState CurrentCustomerState = ECustomerState::ECS_NotOrdering;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Customer|UI")
	TObjectPtr<UWidgetComponent> RequestWidgetComponent = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ATargetPoint> WaitTargetPoint = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ATargetPoint> ExitTargetPoint = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ATargetPoint> CurrentMoveTarget = nullptr;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ACustomerManager> OwningCustomerManager = nullptr;

};
