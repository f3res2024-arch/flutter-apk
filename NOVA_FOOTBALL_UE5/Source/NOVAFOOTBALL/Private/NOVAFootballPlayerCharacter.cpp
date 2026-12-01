#include "NOVAFootballPlayerCharacter.h"
#include "NOVAFootballBall.h"
#include "GameFramework/CharacterMovementComponent.h"

ANOVAFootballPlayerCharacter::ANOVAFootballPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 720.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = JogSpeed;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
    GetCharacterMovement()->GroundFriction = 7.0f;
}

void ANOVAFootballPlayerCharacter::SetSprinting(bool bSprinting)
{
    GetCharacterMovement()->MaxWalkSpeed = bSprinting ? SprintSpeed : JogSpeed;
}

void ANOVAFootballPlayerCharacter::KickBall(ANOVAFootballBall* Ball, const FVector& Direction, float Power)
{
    if (!Ball) return;
    Ball->Kick(Direction, Power);
}
