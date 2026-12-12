// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BillboardComponent.h"
#include "SpaceTestMarker.generated.h"

UCLASS()
class SPACESIMCORE_API ASpaceTestMarker : public AActor
{
	GENERATED_BODY()

public:
	ASpaceTestMarker();

	// Distância em quilómetros a que este marcador está da origem (0,0,0)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Space Test")
	float DistanceKm = 0.0f;

	// Eixo ao longo do qual o marcador é colocado (X por padrão)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Space Test")
	FVector Direction = FVector::ForwardVector;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBillboardComponent* Billboard;

	// Texto de debug desenhado no mundo (via DrawDebugString no Tick, opcional)
	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugText = false;

public:
	// Retorna a posição absoluta do marcador no mundo
	UFUNCTION(BlueprintCallable, Category = "Space Test")
	FVector GetWorldPosition() const;

	// Retorna a distância em quilómetros até à posição dada
	UFUNCTION(BlueprintCallable, Category = "Space Test")
	float GetDistanceToKm(const FVector& OtherPosition) const;
};
