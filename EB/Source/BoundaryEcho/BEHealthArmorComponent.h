#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BEHealthArmorComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBEOnVitalsChanged, float, Health, float, Armor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBEOnDeath);

UCLASS(ClassGroup=(BoundaryEcho), meta=(BlueprintSpawnableComponent))
class BOUNDARYECHO_API UBEHealthArmorComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UBEHealthArmorComponent();

    UFUNCTION(BlueprintCallable, Category="Vitals")
    float ApplyShieldFirstDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category="Vitals")
    void ResetVitals();

    UFUNCTION(BlueprintPure, Category="Vitals")
    float GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category="Vitals")
    float GetArmor() const { return Armor; }

    UFUNCTION(BlueprintPure, Category="Vitals")
    float GetMaxHealth() const { return MaxHealth; }

    UFUNCTION(BlueprintPure, Category="Vitals")
    float GetMaxArmor() const { return MaxArmor; }

    UFUNCTION(BlueprintPure, Category="Vitals")
    bool IsDead() const { return Health <= 0.0f; }

    UPROPERTY(BlueprintAssignable, Category="Vitals")
    FBEOnVitalsChanged OnVitalsChanged;

    UPROPERTY(BlueprintAssignable, Category="Vitals")
    FBEOnDeath OnDeath;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Vitals", meta=(ClampMin="1.0"))
    float MaxHealth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Vitals", meta=(ClampMin="0.0"))
    float MaxArmor = 100.0f;

private:
    UPROPERTY(VisibleInstanceOnly, Category="Vitals")
    float Health = 100.0f;

    UPROPERTY(VisibleInstanceOnly, Category="Vitals")
    float Armor = 100.0f;
};
