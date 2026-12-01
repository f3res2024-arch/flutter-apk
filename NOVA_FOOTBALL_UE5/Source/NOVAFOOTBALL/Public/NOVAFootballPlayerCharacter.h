#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NOVAFootballPlayerCharacter.generated.h"

UCLASS()
class NOVAFOOTBALL_API ANOVAFootballPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ANOVAFootballPlayerCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Football|Movement")
    float SprintSpeed = 850.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Football|Movement")
    float JogSpeed = 560.0f;

    UFUNCTION(BlueprintCallable, Category="Football|Movement")
    void SetSprinting(bool bSprinting);

    UFUNCTION(BlueprintCallable, Category="Football|Ball")
    void KickBall(class ANOVAFootballBall* Ball, const FVector& Direction, float Power);
};
