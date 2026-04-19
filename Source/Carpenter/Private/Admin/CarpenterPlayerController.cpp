#include "Admin/CarpenterPlayerController.h"
#include "Widget/SharedBudget.h"
#include "Admin/CarpenterGameState.h"

void ACarpenterPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	if (SharedBudgetWidgetClass)
	{
		SharedBudgetWidget = CreateWidget<USharedBudget>(this, SharedBudgetWidgetClass);
		if (SharedBudgetWidget)
		{
			SharedBudgetWidget->AddToViewport();
		}
	}

	CachedCarpenterGameState = GetWorld() ? GetWorld()->GetGameState<ACarpenterGameState>() : nullptr;
	if (!CachedCarpenterGameState)
	{
		return;
	}

	CachedCarpenterGameState->OnSharedBudgetChanged.RemoveAll(this);
	CachedCarpenterGameState->OnSharedBudgetChanged.AddUObject(this, &ThisClass::HandleSharedBudgetChanged);
	HandleSharedBudgetChanged(CachedCarpenterGameState->GetSharedBudget());
}

void ACarpenterPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (CachedCarpenterGameState)
	{
		CachedCarpenterGameState->OnSharedBudgetChanged.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

void ACarpenterPlayerController::HandleSharedBudgetChanged(int32 NewBudget)
{
	if (SharedBudgetWidget)
	{
		SharedBudgetWidget->UpdateText(NewBudget);
	}
}
