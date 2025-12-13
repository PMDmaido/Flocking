#include "FlockingGameModeBase.h"

AFlockingGameModeBase::AFlockingGameModeBase() {
    AgentMesh = CreateDefaultSubobject<UStaticMeshComponent>("AgentMesh");
    PrimaryActorTick.bCanEverTick = true;
}

void AFlockingGameModeBase::BeginPlay() {
	Super::BeginPlay();

	AActor* SpawnedBounds = nullptr;

	if (BoundsBoxClass)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride =
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		SpawnedBounds = GetWorld()->SpawnActor<AActor>(
			BoundsBoxClass,
			FVector(0.f, 0.f, 800.f),
			FRotator::ZeroRotator,
			Params
		);
	}

	Manager = NewObject<UFlockingManager>(this);
	Manager->Init(GetWorld(), AgentMesh, SpawnedBounds);
}

void AFlockingGameModeBase::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
    Manager->Flock();
};