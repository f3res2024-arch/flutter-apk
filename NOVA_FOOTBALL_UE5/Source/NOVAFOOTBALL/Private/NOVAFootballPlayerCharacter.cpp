#include "NOVAFootballPlayerCharacter.h"
#include "NOVAFootballBall.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"

ANOVAFootballPlayerCharacter::ANOVAFootballPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 720.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = JogSpeed;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
    GetCharacterMovement()->GroundFriction = 7.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 620.0f;
    CameraBoom->SetRelativeRotation(FRotator(-48.0f, 0.0f, 0.0f));
    CameraBoom->bUsePawnControlRotation = false;
    CameraBoom->bDoCollisionTest = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ANOVAFootballPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ANOVAFootballPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ANOVAFootballPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAction(TEXT("Kick"), IE_Pressed, this, &ANOVAFootballPlayerCharacter::KickPressed);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &ANOVAFootballPlayerCharacter::SetSprinting, true);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &ANOVAFootballPlayerCharacter::SetSprinting, false);
}

void ANOVAFootballPlayerCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}

void ANOVAFootballPlayerCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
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

void ANOVAFootballPlayerCharacter::KickPressed()
{
    if (!GetWorld()) return;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 35.0f);
    const FVector End = Start + GetActorForwardVector() * 230.0f;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(FootballKick), false, this);
    FHitResult Hit;
    const FCollisionShape Shape = FCollisionShape::MakeSphere(95.0f);
    if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_PhysicsBody, Shape, Params))
    {
        if (ANOVAFootballBall* Ball = Cast<ANOVAFootballBall>(Hit.GetActor()))
        {
            const FVector ShotDirection = (GetActorForwardVector() + FVector(0.0f, 0.0f, 0.10f)).GetSafeNormal();
            Ball->Kick(ShotDirection, 100.0f);
        }
    }
}
