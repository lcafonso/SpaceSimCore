// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceTestMarker.h"
#include "Components/BillboardComponent.h"
#include "Engine/Texture2D.h"
#include "UObject/ConstructorHelpers.h"

ASpaceTestMarker::ASpaceTestMarker()
{
	PrimaryActorTick.bCanEverTick = false;

	Billboard = CreateDefaultSubobject<UBillboardComponent>(TEXT("Billboard"));
	RootComponent = Billboard;

	// Ícone pequeno e visível no Editor para servir de marcador espacial
	static ConstructorHelpers::FObjectFinder<UTexture2D> IconTexture(TEXT("/Engine/EditorResources/Sounds/S_AudioCube.S_AudioCube"));
	if (IconTexture.Succeeded())
	{
		Billboard->SetSprite(IconTexture.Object);
	}
	Billboard->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
	Billboard->bIsScreenSizeScaled = false;
}

void ASpaceTestMarker::BeginPlay()
{
	Super::BeginPlay();

	if (!bDrawDebugText)
	{
		return;
	}

	// Coloca o marcador na distância indicada ao longo da direção especificada
	const FVector WorldPosition = Direction * DistanceKm * 1000.0f;
	SetActorLocation(WorldPosition, true);
}

FVector ASpaceTestMarker::GetWorldPosition() const
{
	return GetActorLocation();
}

float ASpaceTestMarker::GetDistanceToKm(const FVector& OtherPosition) const
{
	return FVector::Dist(GetActorLocation(), OtherPosition) / 1000.0f;
}
