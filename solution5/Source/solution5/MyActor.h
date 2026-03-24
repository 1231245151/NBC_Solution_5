// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class SOLUTION5_API AMyActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMyActor();

	int EventCount;
	int RandomCount;
	int currentCount;
	float RandomTime;
	float DelayTime;
	float transoffset;
	double accdistance;
	bool IsFinish;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void InitialPos();
	void Movement(FVector _vector);
	void Turn(FRotator _rotation);
	void RandomTranslate();

	void TriggerEvent();
	void EndReport();

};
