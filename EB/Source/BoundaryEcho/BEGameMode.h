#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BEGameMode.generated.h"

class UMaterialInterface;
class UStaticMesh;

UCLASS()
class BOUNDARYECHO_API ABEGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ABEGameMode();

protected:
    virtual void StartPlay() override;

private:
    void BuildGrayboxArena();
    void SpawnBlock(const FString& Name, const FVector& Location, const FVector& Scale,
        const FLinearColor& Color, const FRotator& Rotation = FRotator::ZeroRotator);
    void SpawnLighting();

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> ShapeMaterial;
};
