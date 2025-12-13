#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FlockingManager.h"
#include "FlockingGameModeBase.generated.h"

UCLASS()
class FLOCKING_API AFlockingGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFlockingGameModeBase();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wind")
	FVector WindDirection = FVector(1.f, 0.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wind", meta=(ClampMin="0.0", ClampMax="200.0"))
	float WindStrength = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bounds")
	TSubclassOf<AActor> BoundsBoxClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wind", meta = (ClampMin = "0.0", ClampMax = "500.0"))
	float SwirlStrength = 80.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wind")
	bool bUseSwirlWind = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wind", meta = (ClampMin = "0.0", ClampMax = "200.0"))
	float VerticalSwirlStrength = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wind", meta = (ClampMin = "0.1", ClampMax = "5.0"))
	float VerticalSwirlSpeed = 1.f;


protected:
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* AgentMesh;

	UPROPERTY()
	UFlockingManager* Manager;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};