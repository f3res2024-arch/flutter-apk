#include "NOVAFootballGameMode.h"
#include "NOVAFootballPlayerCharacter.h"

ANOVAFootballGameMode::ANOVAFootballGameMode()
{
    DefaultPawnClass = ANOVAFootballPlayerCharacter::StaticClass();
}
