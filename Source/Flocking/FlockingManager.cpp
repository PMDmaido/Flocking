#include "FlockingManager.h"
#include "Agent.h"

#include "FlockingGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"


#define AGENT_COUNT 70 

void UFlockingManager::Init(UWorld* world, UStaticMeshComponent* mesh, AActor* boundsActor) {
    UE_LOG(LogTemp, Warning, TEXT("MANAGER INIT"));

    World = world;
	BoundsActor = boundsActor;

	if (BoundsActor)
	{
		if (UBoxComponent* Box = BoundsActor->FindComponentByClass<UBoxComponent>())
		{
			BoundsExtent = Box->GetUnscaledBoxExtent();
		}
	}


    float incr = (PI * 2.f) / AGENT_COUNT;
    for (int i = 0; i < AGENT_COUNT; i++) {
        if (World != nullptr) {
            FRotator rotation = FRotator();

            FVector location = FVector();
            location.X = FMath::Sin(incr * i) * 150.f;
            location.Y = FMath::Cos(incr * i) * 150.f; //Y instead of Z 
			location.Z = 100.f; // height above ground

            AAgent* agent = World->SpawnActor<AAgent>(location, rotation);
            agent->Init(mesh, i);

			//agent->Velocity = FMath::VRand() * 150.f; // Random initial velocity
			FVector dir = FMath::VRand();

			// If "down", flip it upward
			if (dir.Z < 0.f)
			{
				dir.Z *= -1.f;
			}

			// normalize after flipping
			dir = dir.GetSafeNormal();

			agent->Velocity = dir * 150.f;


            Agents.Add(agent);
        }
    }

    initialized = true;
}

void UFlockingManager::Flock()
{
	if (!initialized || !World) return;

	AFlockingGameModeBase* GM =
		Cast<AFlockingGameModeBase>(UGameplayStatics::GetGameMode(World));

	FVector center = BoundsActor ? BoundsActor->GetActorLocation() : FVector::ZeroVector;

	float swirlStrength = GM ? GM->SwirlStrength : 0.f;
	float vertStrength = GM ? GM->VerticalSwirlStrength : 0.f;
	float vertSpeed = GM ? GM->VerticalSwirlSpeed : 1.f;

	for (AAgent* A : Agents)
	{
		if (!A) continue;

		FVector v1 = RuleCohesion(A) * CohesionWeight;
		FVector v2 = RuleSeparation(A) * SeparationWeight;
		FVector v3 = RuleAlignment(A) * AlignmentWeight;

		FVector v4 = BoundPosition(A);

		FVector v5 = FVector::ZeroVector;
		if (swirlStrength > 0.f || vertStrength > 0.f)
		{
			v5 = SwirlWind(A, center, swirlStrength, vertStrength, vertSpeed);
		}

		A->Velocity += (v1 + v2 + v3 + v4 + v5);


		LimitSpeed(A);
	}
}

FVector UFlockingManager::RuleCohesion(AAgent* Self)
{
	FVector perceivedCenter = FVector::ZeroVector;
	int count = 0;

	const FVector selfPos = Self->GetActorLocation();

	for (AAgent* Other : Agents)
	{
		if (!Other || Other == Self) continue;

		const float dist = FVector::Dist(selfPos, Other->GetActorLocation());
		if (dist < NeighborRadius)
		{
			perceivedCenter += Other->GetActorLocation();
			count++;
		}
	}

	if (count == 0) return FVector::ZeroVector;

	perceivedCenter /= (float)count;

	// Move a small portion toward center (like /100 in pseudocode)
	return (perceivedCenter - selfPos) / 100.f;
}

FVector UFlockingManager::RuleSeparation(AAgent* Self)
{
	FVector c = FVector::ZeroVector;
	const FVector selfPos = Self->GetActorLocation();

	for (AAgent* Other : Agents)
	{
		if (!Other || Other == Self) continue;

		FVector diff = Other->GetActorLocation() - selfPos;
		const float dist = diff.Length();

		if (dist > 0.f && dist < SeparationRadius)
		{
			// push away (negative of the displacement)
			c -= diff;
		}
	}

	return c;
}

FVector UFlockingManager::RuleAlignment(AAgent* Self)
{
	FVector perceivedVelocity = FVector::ZeroVector;
	int count = 0;

	const FVector selfPos = Self->GetActorLocation();

	for (AAgent* Other : Agents)
	{
		if (!Other || Other == Self) continue;

		const float dist = FVector::Dist(selfPos, Other->GetActorLocation());
		if (dist < NeighborRadius)
		{
			perceivedVelocity += Other->Velocity;
			count++;
		}
	}

	if (count == 0) return FVector::ZeroVector;

	perceivedVelocity /= (float)count;

	// Match velocity a bit (like /8 in pseudocode)
	return (perceivedVelocity - Self->Velocity) / 8.f;
}

void UFlockingManager::LimitSpeed(AAgent* Self)
{
	const float speed = Self->Velocity.Length();
	if (speed > MaxSpeed)
	{
		Self->Velocity = (Self->Velocity / speed) * MaxSpeed;
	}
}

// Tweak
FVector UFlockingManager::BoundPosition(AAgent* Self)
{
	if (!BoundsActor) return FVector::ZeroVector;

	FVector v = FVector::ZeroVector;

	const FVector p = Self->GetActorLocation();
	const FVector c = BoundsActor->GetActorLocation(); // center
	const FVector e = BoundsExtent;                    // half-size

	const float Xmin = c.X - e.X;
	const float Xmax = c.X + e.X;
	const float Ymin = c.Y - e.Y;
	const float Ymax = c.Y + e.Y;
	const float Zmin = c.Z - e.Z;
	const float Zmax = c.Z + e.Z;

	if (p.X < Xmin) v.X = BoundPush;
	else if (p.X > Xmax) v.X = -BoundPush;

	if (p.Y < Ymin) v.Y = BoundPush;
	else if (p.Y > Ymax) v.Y = -BoundPush;

	if (p.Z < Zmin) v.Z = BoundPush;
	else if (p.Z > Zmax) v.Z = -BoundPush;

	return v;
}


// Wind tweak
FVector UFlockingManager::WindForce() const
{
	return WindDirection.GetSafeNormal() * WindStrength;
}

FVector UFlockingManager::SwirlWind(AAgent* A,	const FVector& Center,	float Strength,	float VerticalStrength, float VerticalSpeed) const
{
	FVector r = A->GetActorLocation() - Center;

	FVector tangent(-r.Y, r.X, 0.f);

	if (tangent.SizeSquared() < 1.f)
		return FVector::ZeroVector;

	tangent = tangent.GetSafeNormal() * Strength;

	const float t = World->GetTimeSeconds();
	tangent.Z = FMath::Sin(t * VerticalSpeed) * VerticalStrength;

	return tangent;
}

