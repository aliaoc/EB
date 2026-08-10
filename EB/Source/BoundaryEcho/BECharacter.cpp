#include "BECharacter.h"

#include "BEHealthArmorComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

ABECharacter::ABECharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 92.0f);

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 72.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;

    Vitals = CreateDefaultSubobject<UBEHealthArmorComponent>(TEXT("Vitals"));

    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = 650.0f;
    GetCharacterMovement()->JumpZVelocity = 460.0f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1900.0f;
}

void ABECharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ABECharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ABECharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ABECharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ABECharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ABECharacter::FireLaser);
    PlayerInputComponent->BindAction(TEXT("TestDamage"), IE_Pressed, this, &ABECharacter::ApplyTestDamage);
    PlayerInputComponent->BindAction(TEXT("ResetVitals"), IE_Pressed, this, &ABECharacter::ResetVitals);
    PlayerInputComponent->BindAction(TEXT("Quit"), IE_Pressed, this, &ABECharacter::QuitGame);
}

float ABECharacter::TakeDamage(const float DamageAmount, const FDamageEvent& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    return Vitals ? Vitals->ApplyShieldFirstDamage(DamageAmount) : 0.0f;
}

bool ABECharacter::IsHitMarkerActive() const
{
    return GetWorld() && GetWorld()->GetTimeSeconds() < HitMarkerEndTime;
}

void ABECharacter::MoveForward(const float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        AddMovementInput(GetActorForwardVector(), Value);
    }
}

void ABECharacter::MoveRight(const float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        AddMovementInput(GetActorRightVector(), Value);
    }
}

void ABECharacter::Turn(const float Value)
{
    AddControllerYawInput(Value);
}

void ABECharacter::LookUp(const float Value)
{
    AddControllerPitchInput(Value);
}

void ABECharacter::FireLaser()
{
    if (!GetWorld() || !Controller)
    {
        return;
    }

    const float CurrentTime = GetWorld()->GetTimeSeconds();
    if (CurrentTime - LastFireTime < FireInterval)
    {
        return;
    }
    LastFireTime = CurrentTime;

    FVector ViewLocation;
    FRotator ViewRotation;
    Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);

    const FVector ShotDirection = ViewRotation.Vector();
    const FVector TraceEnd = ViewLocation + ShotDirection * LaserRange;

    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(PulseLaserTrace), true, this);
    QueryParams.AddIgnoredActor(this);

    FHitResult Hit;
    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        Hit, ViewLocation, TraceEnd, ECC_Visibility, QueryParams);

    const FVector BeamEnd = bHit ? Hit.ImpactPoint : TraceEnd;
    DrawDebugLine(GetWorld(), ViewLocation, BeamEnd, FColor(40, 180, 255), false, 0.08f, 0, 2.5f);

    if (bHit && Hit.GetActor())
    {
        const float AppliedDamage = UGameplayStatics::ApplyPointDamage(
            Hit.GetActor(), LaserDamage, ShotDirection, Hit, Controller, this, nullptr);

        DrawDebugSphere(GetWorld(), Hit.ImpactPoint, 8.0f, 8,
            AppliedDamage > 0.0f ? FColor::White : FColor::Silver, false, 0.08f);

        if (AppliedDamage > 0.0f)
        {
            HitMarkerEndTime = CurrentTime + 0.10f;
        }
    }
}

void ABECharacter::QuitGame()
{
    UKismetSystemLibrary::QuitGame(this, Cast<APlayerController>(Controller), EQuitPreference::Quit, false);
}

void ABECharacter::ApplyTestDamage()
{
    if (Vitals)
    {
        Vitals->ApplyShieldFirstDamage(25.0f);
    }
}

void ABECharacter::ResetVitals()
{
    if (Vitals)
    {
        Vitals->ResetVitals();
    }
}
