#include "BEStationaryEnemy.h"

#include "BEHealthArmorComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ABEStationaryEnemy::ABEStationaryEnemy()
{
    PrimaryActorTick.bCanEverTick = false;

    HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
    SetRootComponent(HitBox);
    HitBox->SetBoxExtent(FVector(38.0f, 38.0f, 115.0f));
    HitBox->SetCollisionProfileName(TEXT("BlockAllDynamic"));

    BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    BodyMesh->SetupAttachment(HitBox);
    BodyMesh->SetRelativeLocation(FVector::ZeroVector);
    BodyMesh->SetRelativeScale3D(FVector(0.48f, 0.34f, 1.40f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
    HeadMesh->SetupAttachment(HitBox);
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 88.0f));
    HeadMesh->SetRelativeScale3D(FVector(0.34f));
    HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(
        TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    if (CubeMesh.Succeeded())
    {
        BodyMesh->SetStaticMesh(CubeMesh.Object);
    }
    if (SphereMesh.Succeeded())
    {
        HeadMesh->SetStaticMesh(SphereMesh.Object);
    }

    StatusText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("StatusText"));
    StatusText->SetupAttachment(HitBox);
    StatusText->SetRelativeLocation(FVector(0.0f, 0.0f, 165.0f));
    StatusText->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
    StatusText->SetHorizontalAlignment(EHTA_Center);
    StatusText->SetWorldSize(28.0f);
    StatusText->SetTextRenderColor(FColor::White);

    Vitals = CreateDefaultSubobject<UBEHealthArmorComponent>(TEXT("Vitals"));
}

void ABEStationaryEnemy::BeginPlay()
{
    Super::BeginPlay();

    Vitals->OnVitalsChanged.AddDynamic(this, &ABEStationaryEnemy::HandleVitalsChanged);
    Vitals->OnDeath.AddDynamic(this, &ABEStationaryEnemy::HandleDeath);
    HandleVitalsChanged(Vitals->GetHealth(), Vitals->GetArmor());

    if (UMaterialInterface* BaseMaterial = BodyMesh->GetMaterial(0))
    {
        UMaterialInstanceDynamic* BodyMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
        BodyMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.9f, 0.12f, 0.05f));
        BodyMesh->SetMaterial(0, BodyMaterial);

        UMaterialInstanceDynamic* HeadMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
        HeadMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.35f, 0.05f));
        HeadMesh->SetMaterial(0, HeadMaterial);
    }
}

float ABEStationaryEnemy::TakeDamage(const float DamageAmount, const FDamageEvent& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    return Vitals ? Vitals->ApplyShieldFirstDamage(DamageAmount) : 0.0f;
}

void ABEStationaryEnemy::HandleVitalsChanged(const float Health, const float Armor)
{
    const FString Label = FString::Printf(TEXT("STATIONARY TARGET\nARMOR %03.0f   HP %03.0f"), Armor, Health);
    StatusText->SetText(FText::FromString(Label));
    StatusText->SetTextRenderColor(Armor > 0.0f ? FColor(60, 190, 255) : FColor(255, 90, 60));
}

void ABEStationaryEnemy::HandleDeath()
{
    StatusText->SetText(FText::FromString(TEXT("TARGET NEUTRALIZED")));
    StatusText->SetTextRenderColor(FColor::Green);
    HitBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BodyMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 82.0f));
    BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -70.0f));
    HeadMesh->SetVisibility(false);
}
