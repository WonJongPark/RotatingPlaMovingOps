// Fill out your copyright notice in the Description page of Project Settings.


#include "AutoDestoryPlatform.h"
#include "TimerManager.h"

// Sets default values
AAutoDestoryPlatform::AAutoDestoryPlatform()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;
    
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
    StaticMeshComp->SetupAttachment(SceneRoot);

    DestoryTime = FMath::RandRange(3.0f, 7.0f);
}

// Called when the game starts or when spawned
void AAutoDestoryPlatform::BeginPlay()
{
    Super::BeginPlay();
    
    GetWorldTimerManager().SetTimer(
        DisappearTimerHandle,
        this,
        &AAutoDestoryPlatform::OnDisappearTimerExpired,
        DestoryTime,
        false
    );
}



// Called every frame
void AAutoDestoryPlatform::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}

void AAutoDestoryPlatform::OnDisappearTimerExpired()
{
    // 1. 액터를 파괴하고 메모리에서 제거
    Destroy();

    // 2. 게임에서만 안 보이게 하고 충돌을 끔(재사용 가능성 고려)
    //if (StaticMeshComp)
    //{
    //    SetActorHiddenInGame(true);
    //    SetActorEnableCollision(false);

    //    // 부울 변수를 반대로 하면 나중에 다시 사용 가능
    //}
}

