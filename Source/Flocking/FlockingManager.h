#pragma once

#include "CoreMinimal.h"
#include "FlockingManager.generated.h"

UCLASS()
class FLOCKING_API UFlockingManager : public UObject
{

public:
	GENERATED_BODY()

	void Init(UWorld* world, UStaticMeshComponent* mesh, AActor* boundsActor);

	void Flock();

private:
	UWorld* World;
	bool initialized;
	TArray<class AAgent*> Agents;

	// Boids tuning
	float NeighborRadius = 300.f;
	float SeparationRadius = 120.f;
	float MaxSpeed = 300.f;

	// Weight of each rule
	float CohesionWeight = 1.0f;
	float SeparationWeight = 1.5f;
	float AlignmentWeight = 1.0f;

	// Rule functions
	FVector RuleCohesion(AAgent* Self);
	FVector RuleSeparation(AAgent* Self);
	FVector RuleAlignment(AAgent* Self);

	void LimitSpeed(AAgent* Self);

	//Tweak
	FVector BoundPosition(AAgent* Self);

	float Bounds = 500.f;
	float BoundPush = 30.f;

	// Wind tweak (constant force applied to all boids)
	FVector WindDirection = FVector(1.f, 0.f, 0.f);
	float WindStrength = 50.f;

	FVector WindForce() const;

	AActor* BoundsActor = nullptr;
	FVector BoundsExtent = FVector(800.f, 800.f, 200.f);

	FVector SwirlWind(AAgent* Agent, const FVector& Center, float Strength, float VerticalStrength, float VerticalSpeed) const;

};