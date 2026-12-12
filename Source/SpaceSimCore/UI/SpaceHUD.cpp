// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Level.h"
#include "Engine/World.h"
#include "ISpaceflightPawn.h"
#include "World/SpaceScaleValidator.h"
#include "World/SpaceTestMarker.h"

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

	// Usa a interface modular de voo (desacoplada da classe concreta da nave)
	ISpaceflightPawn* FlightPawn = Cast<ISpaceflightPawn>(Pawn);

	FVector Velocity;
	float Speed;
	FVector Location;
	FRotator Rotation;

	if (FlightPawn)
	{
		Velocity = FlightPawn->GetFlightVelocity();
		Speed = FlightPawn->GetFlightSpeed();
		Location = FlightPawn->GetFlightLocation();
		Rotation = FlightPawn->GetFlightRotation();
	}
	else
	{
		// Fallback para pawn generico (retrocompatibilidade)
		Velocity = Pawn->GetVelocity();
		Speed = Velocity.Size();
		Location = Pawn->GetActorLocation();
		Rotation = Pawn->GetActorRotation();
	}

	FString SpeedStr = FString::Printf(TEXT("Speed: %.1f u/s"), Speed);
	// Posição com precisão dupla (LWC) para validação de escala espacial
	FString PosStr = FString::Printf(TEXT("Pos: X=%.2f  Y=%.2f  Z=%.2f"), Location.X, Location.Y, Location.Z);
	FString RotStr = FString::Printf(TEXT("Rot: P=%.1f  Y=%.1f  R=%.1f"), Rotation.Pitch, Rotation.Yaw, Rotation.Roll);

	float Scale = 1.0f;
	float Y = 50.0f;
	DrawText(SpeedStr, FColor::White, 50, Y, nullptr, Scale); Y += 20.0f;
	DrawText(PosStr, FColor::White, 50, Y, nullptr, Scale); Y += 20.0f;
	DrawText(RotStr, FColor::White, 50, Y, nullptr, Scale); Y += 30.0f;

	// --- Distâncias até aos marcadores de escala (se existirem) ---
	UWorld* World = GetWorld();
	if (World)
	{
		for (TActorIterator<ASpaceScaleValidator> It(World); It; ++It)
		{
			ASpaceScaleValidator* Validator = *It;
			const TArray<ASpaceTestMarker*>& Markers = Validator->GetMarkers();
			if (Markers.Num() == 0)
			{
				continue;
			}

			FString Header = FString::Printf(TEXT("--- Marcadores de escala (validador: %s) ---"), *Validator->GetActorLabel());
			DrawText(Header, FColor::Yellow, 50, Y, nullptr, Scale); Y += 20.0f;

			for (ASpaceTestMarker* Marker : Markers)
			{
				if (!Marker || Marker->IsPendingKill())
				{
					continue;
				}
				float DistKm = Marker->GetDistanceToKm(Location);
				FString DistStr = FString::Printf(TEXT("  %s: %.3f km"), *Marker->GetActorLabel(), DistKm);
				FColor DistColor = (DistKm < 1.0f) ? FColor::Green : FColor::White;
				DrawText(DistStr, DistColor, 50, Y, nullptr, Scale); Y += 20.0f;
			}

			// Erro de precisão LWC na posição atual da nave
			float ErrorKm = Validator->GetPrecisionErrorKm();
			FString ErrStr = FString::Printf(TEXT("  Erro precisão LWC (nave): %.6f km"), ErrorKm);
			FColor ErrColor = (ErrorKm > 0.001f) ? FColor::Orange : FColor::Green;
			DrawText(ErrStr, ErrColor, 50, Y, nullptr, Scale); Y += 30.0f;

			break; // só mostra o primeiro validador encontrado
		}
	}

	// --- Ajuda de input ---
	FString HelpStr = TEXT("WASD/EQ = mover  |  Mouse = mirar  |  Vírgula/Ponto = rolagem");
	DrawText(HelpStr, FColor::Gray, 50, Canvas->ClipY - 30.0f, nullptr, 0.8f);
}
