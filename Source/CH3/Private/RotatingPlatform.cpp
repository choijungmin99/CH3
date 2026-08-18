#include "RotatingPlatform.h"

ARotatingPlatform::ARotatingPlatform()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	PrimaryActorTick.bCanEverTick = true; // Tick 함수를 사용하기 때문에 true
}

void ARotatingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// DeltaTime을 곱해서 프레임 속도와 상관없이 일정하게 회전
	const FRotator RotationDelta = RotationSpeed * DeltaTime;
	AddActorLocalRotation(RotationDelta);
}
