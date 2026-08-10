#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BECharacter.generated.h"

class UBEHealthArmorComponent;
class UCameraComponent;

UCLASS()
class BOUNDARYECHO_API ABECharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ABECharacter();

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintPure, Category="Vitals")
    UBEHealthArmorComponent* GetVitals() const { return Vitals; }

    bool IsHitMarkerActive() const;

protected:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void FireLaser();
    void ApplyTestDamage();
    void ResetVitals();
    void QuitGame();

private:
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, Category="Vitals")
    TObjectPtr<UBEHealthArmorComponent> Vitals;

    UPROPERTY(EditDefaultsOnly, Category="Weapon")
    float LaserDamage = 34.0f;

    UPROPERTY(EditDefaultsOnly, Category="Weapon")
    float LaserRange = 12000.0f;

    UPROPERTY(EditDefaultsOnly, Category="Weapon")
    float FireInterval = 0.16f;

    float LastFireTime = -100.0f;
    float HitMarkerEndTime = -1.0f;
};
