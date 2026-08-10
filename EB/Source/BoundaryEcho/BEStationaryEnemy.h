#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BEStationaryEnemy.generated.h"

class UBEHealthArmorComponent;
class UBoxComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class BOUNDARYECHO_API ABEStationaryEnemy : public AActor
{
    GENERATED_BODY()

public:
    ABEStationaryEnemy();

    virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void HandleVitalsChanged(float Health, float Armor);

    UFUNCTION()
    void HandleDeath();

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBoxComponent> HitBox;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> BodyMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> HeadMesh;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UTextRenderComponent> StatusText;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBEHealthArmorComponent> Vitals;
};
