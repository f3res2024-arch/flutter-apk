#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NOVAFootballTactics.h"
#include "NOVAFootballTeamAIController.generated.h"

UCLASS()
class NOVAFOOTBALL_API ANOVAFootballTeamAIController : public AAIController
{
    GENERATED_BODY()

public:
    ANOVAFootballTeamAIController();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Football|Tactics")
    ENOVATeamStyle TeamStyle = ENOVATeamStyle::QuickCounter;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Football|Tactics")
    ENOVAPlayerRole PlayerRole = ENOVAPlayerRole::CentralMidfielder;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Football|Tactics")
    FVector HomeOffset = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Football|Tactics")
    float UpdateInterval = 0.35f;

    UFUNCTION(BlueprintCallable, Category="Football|Tactics")
    void SetTeamStyle(ENOVATeamStyle NewStyle);

    UFUNCTION(BlueprintCallable, Category="Football|Tactics")
    void SetHomeOffset(FVector NewOffset);

protected:
    virtual void OnPossess(APawn* InPawn) override;
    virtual void Tick(float DeltaSeconds) override;

private:
    float UpdateAccumulator = 0.0f;
    FVector HomeLocation = FVector::ZeroVector;
    FVector CalculateTacticalTarget() const;
};
