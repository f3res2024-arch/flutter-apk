#include "NOVAFootballMatchState.h"
#include "Net/UnrealNetwork.h"

ANOVAFootballMatchState::ANOVAFootballMatchState()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
}

void ANOVAFootballMatchState::StartMatch()
{
    bMatchRunning = true;
}

void ANOVAFootballMatchState::PauseMatch()
{
    bMatchRunning = false;
}

void ANOVAFootballMatchState::AddGoal(bool bHomeTeam)
{
    if (bHomeTeam) ++HomeScore;
    else ++AwayScore;
}

void ANOVAFootballMatchState::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!HasAuthority() || !bMatchRunning) return;
    MatchElapsedSeconds = FMath::Min(MatchDurationSeconds, MatchElapsedSeconds + DeltaSeconds);
    if (MatchElapsedSeconds >= MatchDurationSeconds) bMatchRunning = false;
}

void ANOVAFootballMatchState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ANOVAFootballMatchState, HomeScore);
    DOREPLIFETIME(ANOVAFootballMatchState, AwayScore);
    DOREPLIFETIME(ANOVAFootballMatchState, MatchElapsedSeconds);
    DOREPLIFETIME(ANOVAFootballMatchState, bMatchRunning);
}
