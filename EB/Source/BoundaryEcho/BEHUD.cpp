#include "BEHUD.h"

#include "BECharacter.h"
#include "BEHealthArmorComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

void ABEHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas)
    {
        return;
    }

    const float CenterX = Canvas->ClipX * 0.5f;
    const float CenterY = Canvas->ClipY * 0.5f;
    const FLinearColor CrosshairColor = FLinearColor(0.35f, 0.85f, 1.0f, 1.0f);

    DrawRect(CrosshairColor, CenterX - 8.0f, CenterY - 1.0f, 6.0f, 2.0f);
    DrawRect(CrosshairColor, CenterX + 2.0f, CenterY - 1.0f, 6.0f, 2.0f);
    DrawRect(CrosshairColor, CenterX - 1.0f, CenterY - 8.0f, 2.0f, 6.0f);
    DrawRect(CrosshairColor, CenterX - 1.0f, CenterY + 2.0f, 2.0f, 6.0f);

    APlayerController* PlayerController = PlayerOwner;
    ABECharacter* Character = PlayerController ? Cast<ABECharacter>(PlayerController->GetPawn()) : nullptr;
    if (Character && Character->GetVitals())
    {
        const UBEHealthArmorComponent* Vitals = Character->GetVitals();
        DrawBar(40.0f, Canvas->ClipY - 92.0f, 270.0f, 18.0f,
            Vitals->GetArmor() / Vitals->GetMaxArmor(), FLinearColor(0.10f, 0.55f, 1.0f),
            FString::Printf(TEXT("ARMOR  %.0f / %.0f"), Vitals->GetArmor(), Vitals->GetMaxArmor()));
        DrawBar(40.0f, Canvas->ClipY - 58.0f, 270.0f, 18.0f,
            Vitals->GetHealth() / Vitals->GetMaxHealth(), FLinearColor(0.95f, 0.16f, 0.10f),
            FString::Printf(TEXT("HEALTH %.0f / %.0f"), Vitals->GetHealth(), Vitals->GetMaxHealth()));

        if (Character->IsHitMarkerActive())
        {
            const FLinearColor HitColor = FLinearColor::White;
            DrawLine(CenterX - 10.0f, CenterY - 10.0f, CenterX - 4.0f, CenterY - 4.0f, HitColor, 2.0f);
            DrawLine(CenterX + 10.0f, CenterY - 10.0f, CenterX + 4.0f, CenterY - 4.0f, HitColor, 2.0f);
            DrawLine(CenterX - 10.0f, CenterY + 10.0f, CenterX - 4.0f, CenterY + 4.0f, HitColor, 2.0f);
            DrawLine(CenterX + 10.0f, CenterY + 10.0f, CenterX + 4.0f, CenterY + 4.0f, HitColor, 2.0f);
        }
    }

    DrawText(TEXT("GRAYBOX 01 / BASIC COMBAT TEST"), FLinearColor::White,
        36.0f, 32.0f, GEngine->GetSmallFont(), 1.15f, false);
    DrawText(TEXT("OBJECTIVE: Break the target's armor, then reduce health to zero."),
        FLinearColor(0.72f, 0.82f, 0.90f), 36.0f, 58.0f, GEngine->GetSmallFont(), 1.0f, false);
    DrawText(TEXT("WASD Move   Mouse Look   Space Jump   LMB Laser   H Test Damage   R Reset"),
        FLinearColor(0.62f, 0.68f, 0.72f), 36.0f, 80.0f, GEngine->GetSmallFont(), 0.95f, false);
    DrawText(TEXT("PULSE LASER  /  INFINITE"), FLinearColor(0.35f, 0.85f, 1.0f),
        Canvas->ClipX - 250.0f, Canvas->ClipY - 58.0f, GEngine->GetSmallFont(), 1.05f, false);
}

void ABEHUD::DrawBar(const float X, const float Y, const float Width, const float Height,
    const float Ratio, const FLinearColor& FillColor, const FString& Label)
{
    const float ClampedRatio = FMath::Clamp(Ratio, 0.0f, 1.0f);
    DrawRect(FLinearColor(0.025f, 0.035f, 0.045f, 0.92f), X, Y, Width, Height);
    DrawRect(FillColor, X + 2.0f, Y + 2.0f, (Width - 4.0f) * ClampedRatio, Height - 4.0f);
    DrawText(Label, FLinearColor::White, X, Y - 18.0f, GEngine->GetSmallFont(), 0.9f, false);
}
