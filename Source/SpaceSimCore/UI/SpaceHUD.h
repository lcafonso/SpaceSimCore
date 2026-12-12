// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SpaceHUD.generated.h"

UCLASS()
class SPACESIMCORE_API ASpaceHUD : public AHUD
{
	GENERATED_BODY()

public:
	ASpaceHUD();

	virtual void DrawHUD() override;
};
