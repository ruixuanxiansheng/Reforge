// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Comps/Comp_InteractionActor.h"
#include "Comp_Interaction.generated.h"

USTRUCT(BlueprintType)
struct FInteractionCandidate
{
	GENERATED_BODY()

	//交互对象actor
	UPROPERTY()
	AActor* Actor = nullptr;

	//得分
	UPROPERTY()
	float Score = 0.f;

	//命中结果
	UPROPERTY()
	FHitResult HitResult;
};


UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REFORGE_API UComp_Interaction : public UActorComponent
{
	GENERATED_BODY()
private:
	//交互候选者数组
	TArray<FInteractionCandidate> InteractionCandidates;

	//交互位置得分计算函数
	void CalculateScore(FInteractionCandidate& Candidate);
public:
    //交互距离
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction",meta = (ClampMin = "0.0", ClampMax = "500.0", UIMin = "0.0", UIMax = "500.0",DisplayName = "交互距离"))
	float InteractionRange = 100.f;

	//交互检测频率
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction",meta = (ClampMin = "0.01", ClampMax = "5.0", UIMin = "0.01", UIMax = "5.0",DisplayName = "交互检测频率"))
	float InteractionFrequency = 0.1f;

	//交互检测半径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction",meta = (ClampMin = "0.0", ClampMax = "500.0", UIMin = "0.0", UIMax = "500.0",DisplayName = "交互检测半径"))
	float InteractionRadius = 100.f;

	//交互检测通道
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	TEnumAsByte<ECollisionChannel> InteractionTraceChannel = ECC_Visibility;

	//检测到的actor
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
	AActor* InteractedActor = nullptr;

	//Owner的Pawn
	APawn* OwnerPawn = nullptr;

public:
	// Sets default values for this component's properties
	UComp_Interaction();

	//交互检测函数
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void PerformInteractionCheck();

	//**
	//****输入事件
	//**

	//输入事件：交互中
	UFUNCTION(BlueprintCallable, Category = "Interaction",server, Reliable)
	void Server_Interacting();

	//输入事件：开始交互
	UFUNCTION(BlueprintCallable, Category = "Interaction",server, Reliable)
	void Server_StartInteraction();

	//输入事件：结束交互
	UFUNCTION(BlueprintCallable, Category = "Interaction",server, Reliable)
	void Server_EndInteraction();

	//**
	//****检测事件
	//**

	//事件:检测到
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnInteractionChecked(AActor* AInteractedActor);

	//事件：结束检测
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnInteractionCheckEnded(AActor* AInteractedActor);

	//**
	//****分发事件
	//**

	//事件：交互前
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnInteractionStarted(AActor* AInteractedActor);

	//事件：交互中
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnInteractionUpdated(AActor* AInteractedActor);

	//事件：交互结束
	UFUNCTION(BlueprintImplementableEvent, Category = "Interaction")
	void OnInteractionEnded(AActor* AInteractedActor);

	//**
	//****定时器
	//**

	//InteractionTimerHandle
	FTimerHandle InteractionTimerHandle;
	//开始定时器
	void StartInteractionTimer();
	//结束定时器
	void StopInteractionTimer();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


};
