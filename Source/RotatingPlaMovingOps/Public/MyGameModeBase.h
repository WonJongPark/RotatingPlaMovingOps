// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class ROTATINGPLAMOVINGOPS_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void StartPlay() override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TArray<TSubclassOf<AActor>> SpawnableActorClasses;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	float SpawnRange = 3300.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	int32 SpawnCount = 5;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	float SpawnDelay = 1.0f;

private:
	FTimerHandle SpawnTimerHandle;
	int32 CurrentSpawnCount = 0;

	void SpawnActorDelayed();
};
