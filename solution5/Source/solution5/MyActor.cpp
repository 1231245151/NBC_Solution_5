// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"


// Sets default values
AMyActor::AMyActor()
    :AActor()
    , EventCount(0)
    , RandomCount(10)
    , currentCount(0)
    , RandomTime(1.f)
    , DelayTime(0.f)
    , transoffset(100.f)
    , accdistance(0.f)
    , IsFinish(false)
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
    Super::BeginPlay();

    // 초기 위치 설정
    InitialPos();
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    DelayTime += DeltaTime;

    // 설정된 시간마다 함수호출, 설정된 횟수까지반복
    if (currentCount < RandomCount && DelayTime >= RandomTime)
    {
        // 랜덤위치이동
        RandomTranslate();
        DelayTime = 0.f;

        ++currentCount;
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("현재 이동 횟수 : %d"), currentCount));

        // 50퍼확률 호출
        TriggerEvent();
    }

    // 종료시 호출
    if (!IsFinish && currentCount >= RandomCount)
    {
        // 결산 디버그 호출
        EndReport();
        // 끝낫음을 알려 여기에 여러번 들어오는걸 방지
        IsFinish = true;
    }
}

void AMyActor::InitialPos()
{
    SetActorLocation(FVector(0, 50, 0));

    // Vector값을 출력하기위해 tostring을 통해 문자열로 바꿔 출력
    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("초기위치 변경 : %s"), *GetActorLocation().ToString()));
}

void AMyActor::Movement(FVector _vector)
{
    FVector oddpos = GetActorLocation();

    // 특정 좌표로 이동
    SetActorLocation(_vector);

    // 얼마나 어디로 이동했는가 출력
    FVector newpos = GetActorLocation();
    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("위치 이동 : %s"), *newpos.ToString()));

    // 얼마나 이동했는가 표기
    double distance = FVector::Dist(newpos, oddpos);
    accdistance += distance;
    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("%.1f cm만큼 이동하였습니다."), distance));
}

void AMyActor::Turn(FRotator _rotation)
{
    SetActorRotation(_rotation);

    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("회전 : %s"), *GetActorRotation().ToString()));
}

void AMyActor::RandomTranslate()
{
    // 랜덤 이동
    float PosX = FMath::RandRange(-transoffset, transoffset);
    float PosY = FMath::RandRange(-transoffset, transoffset);
    float PosZ = FMath::RandRange(-transoffset, transoffset);

    FVector originalPos = GetActorLocation();
    originalPos += FVector(PosX, PosY, PosZ);
    Movement(originalPos);

    // 랜덤 회전
    float RotX = FMath::RandRange(-transoffset, transoffset);
    float RotY = FMath::RandRange(-transoffset, transoffset);
    float RotZ = FMath::RandRange(-transoffset, transoffset);

    FRotator originalRot = GetActorRotation();
    originalRot += FRotator(PosX, PosY, PosZ);
    Turn(originalRot);


}

void AMyActor::TriggerEvent()
{
    // 트리거 조건 = 회전 시마다 50퍼 확률
    // 해당 함수로 왔다면 현재 이동중인상태일것 고려하기
    if (FMath::RandRange(0, 1) == 0)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, FString::Printf(TEXT("50% 확률로 이벤트 발생!!!")));
        ++EventCount;
    }
}

void AMyActor::EndReport()
{
    // 도합결과를 출력한다.
    GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("종료되었습니다!")));
    GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("총 이동 거리: %f cm"), accdistance));
    GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, FString::Printf(TEXT("총 이벤트 발생 횟수: %d 번"), EventCount));
}
