// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase.h"

void AMyGameModeBase::StartPlay()
{
    Super::StartPlay();

    if (SpawnableActorClasses.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("There is no SpawnableActorClass in GameMode"));
        return;
    }

    CurrentSpawnCount = 0;

    GetWorldTimerManager().SetTimer(
        SpawnTimerHandle,
        this,
        &AMyGameModeBase::SpawnActorDelayed,
        SpawnDelay,
        true
    );

    SpawnActorDelayed();
}

void AMyGameModeBase::SpawnActorDelayed()
{
    if (CurrentSpawnCount >= SpawnCount)
    {
        GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
        return;
    }

    int32 RandomIndex = FMath::RandRange(0, SpawnableActorClasses.Num() - 1);
    TSubclassOf<AActor> SelectedClass = SpawnableActorClasses[RandomIndex];

    if (SelectedClass)
    {
        float RandomX = FMath::FRandRange(-SpawnRange, SpawnRange);
        float RandomY = FMath::FRandRange(-SpawnRange, SpawnRange);
        FVector SpawnLocation(RandomX, RandomY, 400.0f);

        FRotator SpawnRotation = FRotator::ZeroRotator;

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

        GetWorld()->SpawnActor<AActor>(SelectedClass, SpawnLocation, SpawnRotation, SpawnParams);
    }

    CurrentSpawnCount++;
}
