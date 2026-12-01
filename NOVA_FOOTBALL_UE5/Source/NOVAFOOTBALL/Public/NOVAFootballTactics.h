#pragma once

#include "CoreMinimal.h"
#include "NOVAFootballTactics.generated.h"

UENUM(BlueprintType)
enum class ENOVATeamStyle : uint8
{
    Possession UMETA(DisplayName="Possession Game"),
    QuickCounter UMETA(DisplayName="Quick Counter"),
    LongBallCounter UMETA(DisplayName="Long Ball Counter"),
    OutWide UMETA(DisplayName="Out Wide"),
    LongBall UMETA(DisplayName="Long Ball")
};

UENUM(BlueprintType)
enum class ENOVAPlayerRole : uint8
{
    Goalkeeper, CentreBack, FullBack, DefensiveMidfielder,
    CentralMidfielder, AttackingMidfielder, Winger, Striker
};
