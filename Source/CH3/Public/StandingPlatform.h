#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "StandingPlatform.generated.h"

UCLASS()
class CH3_API AStandingPlatform : public AActor
{
	GENERATED_BODY()

public:
	AStandingPlatform();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Components")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform|Components")
	UStaticMeshComponent* StaticMeshComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Movement", meta = (ClampMin = "0.0"))
	float MoveSpeed = 200.0f; // 초당 이동 거리

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Movement", meta = (ClampMin = "0.0"))
	float MaxRange = 500.0f; // 시작 위치로부터 최대 이동 거리

	FVector StartLocation; // 게임 시작 시 발판이 배치되어 있던 위치

	float MoveDirection = 1.0f; // 1: 도착점 방향, -1: 시작점 방향

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
