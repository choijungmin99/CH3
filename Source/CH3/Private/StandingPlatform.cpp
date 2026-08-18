#include "StandingPlatform.h"

AStandingPlatform::AStandingPlatform()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	PrimaryActorTick.bCanEverTick = true; // Tick 함수를 사용하기 때문에 true
}

void AStandingPlatform::BeginPlay()
{
	Super::BeginPlay();

	// 레벨에 배치된 위치를 시작점으로 저장
	StartLocation = GetActorLocation();
	MoveDirection = 1.0f;
}

void AStandingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (MaxRange <= 0.0f)
	{
		SetActorLocation(StartLocation);
		MoveDirection = 1.0f;
		return;
	}

	if (MoveSpeed <= 0.0f)
	{
		return;
	}

	// X축 방향으로 이번 프레임에 이동할 거리
	const FVector MoveDelta(MoveSpeed * MoveDirection * DeltaTime, 0.0f, 0.0f);
	AddActorWorldOffset(MoveDelta);

	// 시작 위치를 기준으로 X축에서 이동한 거리
	const float MovedDistance = GetActorLocation().X - StartLocation.X;

	// 최대 범위에 도달하면 시작점 방향으로 전환
	if (MovedDistance >= MaxRange)
	{
		FVector EndLocation = StartLocation;
		EndLocation.X += MaxRange;

		// 범위를 넘어간 위치를 정확히 보정
		SetActorLocation(EndLocation);
		MoveDirection = -1.0f;
	}
	// 시작 위치까지 돌아오면 다시 도착점 방향으로 전환
	else if (MovedDistance <= 0.0f)
	{
		SetActorLocation(StartLocation);
		MoveDirection = 1.0f;
	}
}
