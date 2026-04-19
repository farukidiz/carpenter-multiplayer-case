#include "Admin/CustomerManager.h"
#include "Character/CustomerActor.h"
#include "Engine/TargetPoint.h"

ACustomerManager::ACustomerManager()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;
}

void ACustomerManager::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		SpawnCustomer();
	}
}

void ACustomerManager::SpawnCustomer()
{
	if (!HasAuthority() || !CheckForSpawning())
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ACustomerActor* SpawnedCustomer = GetWorld()->SpawnActor<ACustomerActor>(
		CustomerClass,
		SpawnPoint->GetActorLocation(),
		SpawnPoint->GetActorRotation(),
		SpawnParams);

	if (!SpawnedCustomer)
	{
		return;
	}

	ActiveCustomer = SpawnedCustomer;
	SpawnedCustomer->InitializeCustomer(this, WaitPoint, ExitPoint);
}

void ACustomerManager::HandleCustomerServed()
{
	if (HasAuthority() && IsValid(ActiveCustomer))
	{
		ActiveCustomer->HandleDeliveryFinished();
	}
}

void ACustomerManager::HandleCustomerExitFinished(ACustomerActor* FinishedCustomer)
{
	if (!HasAuthority() || !IsValid(FinishedCustomer) || FinishedCustomer != ActiveCustomer)
	{
		return;
	}

	ActiveCustomer = nullptr;
	SpawnCustomer();
}

bool ACustomerManager::CheckForSpawning()
{
	return CustomerClass
		&& SpawnPoint
		&& WaitPoint
		&& ExitPoint
		&& !IsValid(ActiveCustomer);
}
