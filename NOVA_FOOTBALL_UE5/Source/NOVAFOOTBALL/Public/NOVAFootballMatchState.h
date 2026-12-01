#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NOVAFootballMatchState.generated.h"

UCLASS()
class NOVAFOOTBALL_API ANOVAFootballMatchState : public AGameStateBase
{
    GENERATED_BODY()

public:
    ANOVAFootballMatchState();

    UPROPERTY(BlueprintReadOnly, Replicated, Category="Match")
    int32 HomeScore = 0;

    UPROPERTY(BlueprintReadOnly, Replicated, Category="Match")
    int32 AwayScore = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Match")
    float MatchDurationSeconds = 5400.0f;

    UPROPERTY(BlueprintReadOnly, Replicated, Category="Match")
    float MatchElapsedSeconds = 0.0f;

    UPROPERTY(BlueprintReadOnly, Replicated, Category="Match")
    bool bMatchRunning = false;

    UFUNCTION(BlueprintCallable, Category="Match")
    void StartMatch();

    UFUNCTION(BlueprintCallable, Category="Match")
    void PauseMatch();

    UFUNCTION(BlueprintCallable, Category="Match")
    void AddGoal(bool bHomeTeam);

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
    virtual void Tick(float DeltaSeconds) override;
};
