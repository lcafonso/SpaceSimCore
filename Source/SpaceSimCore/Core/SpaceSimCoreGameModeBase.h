// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SpaceSimCoreGameModeBase.generated.h"

// Interface de voo do plugin Spaceflight (desacoplamento modular)
class ISpaceflightPawn;

UCLASS()
class SPACESIMCORE_API ASpaceSimCoreGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASpaceSimCoreGameModeBase();

	// Classe de pawn de voo. Se nao definida, usa o DefaultPawnClass herdado.
	UPROPERTY(EditAnywhere, Category = "Pawn", meta = (AllowAbstract = "false"))
	TSubclassOf<class APawn> FlightPawnClass;

	// Retorna o pawn atual como interface de voo (modular, sem acoplamento a classe concreta)
	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	class ISpaceflightPawn* GetFlightPawnInterface() const;
};
