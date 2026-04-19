#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CustomerManager.generated.h"

class ACustomerActor;
class ATargetPoint;

UCLASS()
class CARPENTER_API ACustomerManager : public AActor
{
	GENERATED_BODY()
	
public:
	ACustomerManager();

	virtual void BeginPlay() override;

	void SpawnCustomer();
	void HandleCustomerServed();
	void HandleCustomerExitFinished(ACustomerActor* FinishedCustomer);

	ACustomerActor* GetActiveCustomer() const { return ActiveCustomer; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Customer")
	TSubclassOf<ACustomerActor> CustomerClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ATargetPoint> SpawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ATargetPoint> WaitPoint;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ATargetPoint> ExitPoint;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Customer")
	TObjectPtr<ACustomerActor> ActiveCustomer;

private:
	bool CheckForSpawning();
};
