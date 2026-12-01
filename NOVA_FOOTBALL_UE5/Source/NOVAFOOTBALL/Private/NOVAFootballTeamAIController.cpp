#include "NOVAFootballTeamAIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "GameFramework/Pawn.h"

ANOVAFootballTeamAIController::ANOVAFootballTeamAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ANOVAFootballTeamAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    UpdateAccumulator = UpdateInterval;
    if (InPawn) HomeLocation = InPawn->GetActorLocation();
}

void ANOVAFootballTeamAIController::SetTeamStyle(ENOVATeamStyle NewStyle)
{
    TeamStyle = NewStyle;
    UpdateAccumulator = UpdateInterval;
}

void ANOVAFootballTeamAIController::SetHomeOffset(FVector NewOffset)
{
    HomeOffset = NewOffset;
}

FVector ANOVAFootballTeamAIController::CalculateTacticalTarget() const
{
    const APawn* Controlled = GetPawn();
    if (!Controlled) return FVector::ZeroVector;

    FVector Offset = HomeOffset;
    switch (TeamStyle)
    {
        case ENOVATeamStyle::Possession: Offset.X += 90.0f; break;
        case ENOVATeamStyle::QuickCounter: Offset.X += 210.0f; break;
        case ENOVATeamStyle::LongBallCounter: Offset.X += 320.0f; break;
        case ENOVATeamStyle::OutWide:
            if (PlayerRole == ENOVAPlayerRole::Winger || PlayerRole == ENOVAPlayerRole::FullBack)
                Offset.Y *= 1.25f;
            break;
        case ENOVATeamStyle::LongBall: Offset.X += 260.0f; break;
        default: break;
    }

    // The team's tactical origin is the controller's initial pawn position.
    return HomeLocation + Offset;
}

void ANOVAFootballTeamAIController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateAccumulator += DeltaSeconds;
    if (UpdateAccumulator < FMath::Max(0.1f, UpdateInterval)) return;
    UpdateAccumulator = 0.0f;

    const APawn* Controlled = GetPawn();
    if (!Controlled) return;
    const FVector Target = CalculateTacticalTarget();
    if (FVector::DistSquared2D(Controlled->GetActorLocation(), Target) > FMath::Square(120.0f))
        MoveToLocation(Target, 100.0f, true, true, true, false, nullptr, true);
}
