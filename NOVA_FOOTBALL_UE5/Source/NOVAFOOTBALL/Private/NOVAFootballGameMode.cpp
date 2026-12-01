#include "NOVAFootballGameMode.h"
#include "NOVAFootballPlayerCharacter.h"
#include "NOVAFootballMatchState.h"

ANOVAFootballGameMode::ANOVAFootballGameMode()
{
    DefaultPawnClass = ANOVAFootballPlayerCharacter::StaticClass();
    GameStateClass = ANOVAFootballMatchState::StaticClass();
}
