#include "Admin/CarpenterGameMode.h"
#include "Admin/CarpenterGameState.h"
#include "Admin/CarpenterPlayerController.h"

ACarpenterGameMode::ACarpenterGameMode()
{
	GameStateClass = ACarpenterGameState::StaticClass();
	PlayerControllerClass = ACarpenterPlayerController::StaticClass();
}

void ACarpenterGameMode::BeginPlay()
{
	Super::BeginPlay();

}
