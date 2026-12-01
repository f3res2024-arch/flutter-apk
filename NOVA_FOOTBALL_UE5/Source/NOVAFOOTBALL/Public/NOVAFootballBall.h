#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NOVAFootballBall.generated.h"

UCLASS()
class NOVAFOOTBALL_API ANOVAFootballBall : public AActor
{
    GENERATED_BODY()

public:
    ANOVAFootballBall();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ball")
    TObjectPtr<class UStaticMeshComponent> BallMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ball|Physics")
    float KickImpulse = 1800.0f;

    UFUNCTION(BlueprintCallable, Category="Ball")
    void Kick(const FVector& Direction, float Power);

    UFUNCTION(BlueprintCallable, Category="Ball")
    void ApplyCurve(const FVector& Axis, float Strength);
};
