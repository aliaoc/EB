#include "BEHealthArmorComponent.h"

UBEHealthArmorComponent::UBEHealthArmorComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UBEHealthArmorComponent::BeginPlay()
{
    Super::BeginPlay();
    ResetVitals();
}

float UBEHealthArmorComponent::ApplyShieldFirstDamage(const float DamageAmount)
{
    if (DamageAmount <= 0.0f || IsDead())
    {
        return 0.0f;
    }

    float RemainingDamage = DamageAmount;

    const float ArmorDamage = FMath::Min(Armor, RemainingDamage);
    Armor -= ArmorDamage;
    RemainingDamage -= ArmorDamage;

    const float HealthDamage = FMath::Min(Health, RemainingDamage);
    Health -= HealthDamage;

    const float AppliedDamage = ArmorDamage + HealthDamage;
    OnVitalsChanged.Broadcast(Health, Armor);

    if (Health <= 0.0f)
    {
        OnDeath.Broadcast();
    }

    return AppliedDamage;
}

void UBEHealthArmorComponent::ResetVitals()
{
    Health = MaxHealth;
    Armor = MaxArmor;
    OnVitalsChanged.Broadcast(Health, Armor);
}
