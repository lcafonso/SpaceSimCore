// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpaceTestMarker.h"
#include "SpaceScaleValidator.generated.h"

UCLASS()
class SPACESIMCORE_API ASpaceScaleValidator : public AActor
{
	GENERATED_BODY()

public:
	ASpaceScaleValidator();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Se true, spawn automaticamente os 4 marcadores ao começar o jogo
	UPROPERTY(EditAnywhere, Category = "Space Test | Setup")
	bool bAutoSpawn = true;

	// Distâncias dos marcadores em quilómetros (1 km, 10 km, 100 km, 1 000 km)
	UPROPERTY(EditAnywhere, Category = "Space Test | Setup", meta = (ClampMin = "0"))
	TArray<float> MarkerDistancesKm = { 1.0f, 10.0f, 100.0f, 1000.0f };

	// Eixo ao longo do qual os marcadores são colocados
	UPROPERTY(EditAnywhere, Category = "Space Test | Setup")
	FVector MarkerDirection = FVector::ForwardVector;

	// Referências aos marcadores criados
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Space Test | Markers")
	TArray<ASpaceTestMarker*> Markers;

public:
	// Spawn os 4 marcadores de referência nas distâncias indicadas (a partir da origem deste ator)
	UFUNCTION(BlueprintCallable, Category = "Space Test | Setup")
	void SpawnMarkers();

	// Remove todos os marcadores criados por este validador
	UFUNCTION(BlueprintCallable, Category = "Space Test | Setup")
	void ClearMarkers();

	// Valida a precisão de Large World Coordinates: compara a posição do ator
	// representada como double (FVector) vs float (FVector3f / float isolado) e reporta o erro.
	UFUNCTION(BlueprintCallable, Category = "Space Test | Validation")
	void ValidateLWCPrecision() const;

	// Retorna a posição absoluta atual (precisão LWC, double)
	UFUNCTION(BlueprintCallable, Category = "Space Test | Validation")
	FVector GetActorWorldPositionDouble() const;

	// Retorna a posição truncada para float (simula perda de precisão sem LWC)
	UFUNCTION(BlueprintCallable, Category = "Space Test | Validation")
	FVector GetActorWorldPositionFloat() const;

	// Retorna o erro absoluto (em unidades) entre a posição double e a truncada a float
	UFUNCTION(BlueprintCallable, Category = "Space Test | Validation")
	float GetPrecisionErrorUnits() const;

	// Retorna o erro em quilómetros
	UFUNCTION(BlueprintCallable, Category = "Space Test | Validation")
	float GetPrecisionErrorKm() const;

	// Retorna a lista de marcadores criados (acesso só-leitura)
	UFUNCTION(BlueprintCallable, Category = "Space Test | Markers")
	const TArray<ASpaceTestMarker*>& GetMarkers() const { return Markers; }

private:
	// Cria um único marcador à distância indicada (km)
	ASpaceTestMarker* CreateMarker(float DistanceKm, int32 Index);
};
