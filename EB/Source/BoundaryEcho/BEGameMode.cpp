#include "BEGameMode.h"

#include "BECharacter.h"
#include "BEHUD.h"
#include "BEStationaryEnemy.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/PointLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ABEGameMode::ABEGameMode()
{
    DefaultPawnClass = ABECharacter::StaticClass();
    HUDClass = ABEHUD::StaticClass();

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded())
    {
        CubeMesh = CubeAsset.Object;
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset(
        TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (MaterialAsset.Succeeded())
    {
        ShapeMaterial = MaterialAsset.Object;
    }
}

void ABEGameMode::StartPlay()
{
    BuildGrayboxArena();
    Super::StartPlay();

    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (APawn* Pawn = PlayerController->GetPawn())
        {
            Pawn->SetActorLocationAndRotation(FVector(-850.0f, 0.0f, 125.0f), FRotator::ZeroRotator);
        }
    }
}

void ABEGameMode::BuildGrayboxArena()
{
    if (!GetWorld() || !CubeMesh)
    {
        return;
    }

    const FLinearColor FloorColor(0.14f, 0.17f, 0.20f);
    const FLinearColor WallColor(0.24f, 0.28f, 0.32f);
    const FLinearColor CoverColor(0.12f, 0.30f, 0.38f);
    const FLinearColor AccentColor(0.85f, 0.30f, 0.05f);

    SpawnBlock(TEXT("Floor"), FVector(0.0f, 0.0f, -25.0f), FVector(24.0f, 18.0f, 0.5f), FloorColor);
    SpawnBlock(TEXT("NorthWall"), FVector(0.0f, 900.0f, 200.0f), FVector(24.0f, 0.5f, 4.5f), WallColor);
    SpawnBlock(TEXT("SouthWall"), FVector(0.0f, -900.0f, 200.0f), FVector(24.0f, 0.5f, 4.5f), WallColor);
    SpawnBlock(TEXT("EastWall"), FVector(1200.0f, 0.0f, 200.0f), FVector(0.5f, 18.0f, 4.5f), WallColor);
    SpawnBlock(TEXT("WestWall"), FVector(-1200.0f, 0.0f, 200.0f), FVector(0.5f, 18.0f, 4.5f), WallColor);

    SpawnBlock(TEXT("CoverA"), FVector(-250.0f, -330.0f, 75.0f), FVector(1.4f, 1.0f, 1.5f), CoverColor);
    SpawnBlock(TEXT("CoverB"), FVector(160.0f, 360.0f, 75.0f), FVector(1.4f, 1.0f, 1.5f), CoverColor);
    SpawnBlock(TEXT("LowCover"), FVector(390.0f, -180.0f, 48.0f), FVector(2.2f, 0.65f, 0.95f), CoverColor);
    SpawnBlock(TEXT("TargetBackstop"), FVector(850.0f, 0.0f, 145.0f), FVector(0.35f, 5.2f, 3.2f), AccentColor);

    SpawnBlock(TEXT("Platform"), FVector(-620.0f, 560.0f, 115.0f), FVector(3.3f, 2.6f, 0.35f), WallColor);
    SpawnBlock(TEXT("Step1"), FVector(-520.0f, 280.0f, 25.0f), FVector(1.1f, 1.0f, 0.5f), WallColor);
    SpawnBlock(TEXT("Step2"), FVector(-600.0f, 370.0f, 55.0f), FVector(1.1f, 1.0f, 0.5f), WallColor);
    SpawnBlock(TEXT("Step3"), FVector(-650.0f, 460.0f, 85.0f), FVector(1.1f, 1.0f, 0.5f), WallColor);

    FActorSpawnParameters EnemySpawnParams;
    EnemySpawnParams.Name = TEXT("StationaryTarget");
    EnemySpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    GetWorld()->SpawnActor<ABEStationaryEnemy>(ABEStationaryEnemy::StaticClass(),
        FVector(690.0f, 0.0f, 92.0f), FRotator::ZeroRotator, EnemySpawnParams);

    SpawnLighting();
}

void ABEGameMode::SpawnBlock(const FString& Name, const FVector& Location, const FVector& Scale,
    const FLinearColor& Color, const FRotator& Rotation)
{
    FActorSpawnParameters SpawnParams;
    SpawnParams.Name = FName(*Name);
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AStaticMeshActor* Block = GetWorld()->SpawnActor<AStaticMeshActor>(
        AStaticMeshActor::StaticClass(), Location, Rotation, SpawnParams);
    if (!Block)
    {
        return;
    }

    Block->SetActorScale3D(Scale);
    UStaticMeshComponent* MeshComponent = Block->GetStaticMeshComponent();
    MeshComponent->SetMobility(EComponentMobility::Movable);
    MeshComponent->SetStaticMesh(CubeMesh);
    MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));

    if (ShapeMaterial)
    {
        UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(ShapeMaterial, Block);
        Material->SetVectorParameterValue(TEXT("Color"), Color);
        MeshComponent->SetMaterial(0, Material);
    }
}

void ABEGameMode::SpawnLighting()
{
    const FVector LightLocations[] =
    {
        FVector(-700.0f, -500.0f, 480.0f),
        FVector(-150.0f, 500.0f, 480.0f),
        FVector(500.0f, -450.0f, 480.0f),
        FVector(850.0f, 420.0f, 480.0f)
    };

    for (int32 Index = 0; Index < UE_ARRAY_COUNT(LightLocations); ++Index)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.Name = FName(*FString::Printf(TEXT("ArenaLight_%d"), Index));
        APointLight* Light = GetWorld()->SpawnActor<APointLight>(
            APointLight::StaticClass(), LightLocations[Index], FRotator::ZeroRotator, SpawnParams);

        if (Light)
        {
            if (UPointLightComponent* LightComponent = Cast<UPointLightComponent>(Light->GetLightComponent()))
            {
                LightComponent->SetMobility(EComponentMobility::Movable);
                LightComponent->SetIntensity(3800.0f);
                LightComponent->SetAttenuationRadius(1300.0f);
                LightComponent->SetLightColor(Index == 3 ? FLinearColor(1.0f, 0.42f, 0.20f) :
                    FLinearColor(0.48f, 0.72f, 1.0f));
                LightComponent->SetCastShadows(true);
            }
        }
    }
}
