#include "NOVAFootballBall.h"
#include "Components/StaticMeshComponent.h"

ANOVAFootballBall::ANOVAFootballBall()
{
    PrimaryActorTick.bCanEverTick = false;
    BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
    SetRootComponent(BallMesh);
    BallMesh->SetSimulatePhysics(true);
    BallMesh->SetEnableGravity(true);
    BallMesh->SetNotifyRigidBodyCollision(true);
    BallMesh->SetLinearDamping(0.12f);
    BallMesh->SetAngularDamping(0.08f);
    BallMesh->SetMassOverrideInKg(NAME_None, 0.43f, true);
    BallMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
}

void ANOVAFootballBall::Kick(const FVector& Direction, float Power)
{
    if (!BallMesh || !BallMesh->IsSimulatingPhysics()) return;
    const FVector SafeDirection = Direction.GetSafeNormal();
    BallMesh->AddImpulse(SafeDirection * FMath::Max(0.0f, Power) * KickImpulse / 100.0f, NAME_None, true);
}

void ANOVAFootballBall::ApplyCurve(const FVector& Axis, float Strength)
{
    if (!BallMesh || !BallMesh->IsSimulatingPhysics()) return;
    BallMesh->AddTorqueInRadians(Axis.GetSafeNormal() * Strength, NAME_None, true);
}
