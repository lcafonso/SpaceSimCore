// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceHUD.h"
#include "Engine/Canvas.h"
#include "Ship/SpaceShip.h"

ASpaceHUD::ASpaceHUD()
{
}

void ASpaceHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas)
	{
		return;
	}

	APlayerController* PC = GetOwningPlayerController();
	if (!PC)
	{
		return;
	}

	APawn* Pawn = PC->GetPawn();
	if (!Pawn)
	{
		return;
	}

	FVector Velocity = Pawn->GetVelocity();
	float Speed = Velocity.Size();
	FVector Location = Pawn->GetActorLocation();

	FString SpeedStr = FString::Printf(TEXT("Speed: %.1f u/s"), Speed);
	FString PosStr = FString::Printf(TEXT("Pos: X=%.0f  Y=%.0f  Z=%.0f"), Location.X, Location.Y, Location.Z);
	FString RotStr = FString::Printf(TEXT("Rot: P=%.0f  Y=%.0f  R=%.0f"), Pawn->GetActorRotation().Pitch, Pawn->GetActorRotation().Yaw, Pawn->GetActorRotation().Roll);

	float Scale = 1.0f;
	DrawText(SpeedStr, FColor::White, 50, 50, nullptr, Scale);
	DrawText(PosStr, FColor::White, 50, 70, nullptr, Scale);
	DrawText(RotStr, FColor::White, 50, 90, nullptr, Scale);
}
