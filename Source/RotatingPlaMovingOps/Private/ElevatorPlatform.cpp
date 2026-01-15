// Fill out your copyright notice in the Description page of Project Settings.


#include "ElevatorPlatform.h"

// Sets default values
AElevatorPlatform::AElevatorPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	MaxRange = 200.0f;
	MoveSpeed = FMath::RandRange(50.0f, 500.0f);
	CurrentDirection = 1.0f;
}

// Called when the game starts or when spawned
void AElevatorPlatform::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
}

// Called every frame
void AElevatorPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!FMath::IsNearlyZero(MoveSpeed))
	{
		FVector NewLocation = GetActorLocation();
		float DeltaMove = MoveSpeed * DeltaTime * CurrentDirection;
		NewLocation.Z += DeltaMove;
		if (NewLocation.Z >= StartLocation.Z + MaxRange)
		{
			NewLocation.Z = StartLocation.Z + MaxRange;
			CurrentDirection = -1.0f;
		}
		else if (NewLocation.Z <= StartLocation.Z - MaxRange)
		{
			NewLocation.Z = StartLocation.Z - MaxRange;
			CurrentDirection = 1.0f;
		}

		SetActorLocation(NewLocation);
	}
}

