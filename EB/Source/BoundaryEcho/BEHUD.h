#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BEHUD.generated.h"

UCLASS()
class BOUNDARYECHO_API ABEHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;

private:
    void DrawBar(float X, float Y, float Width, float Height, float Ratio,
        const FLinearColor& FillColor, const FString& Label);
};
