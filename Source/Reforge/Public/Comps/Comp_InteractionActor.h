// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Comp_InteractionActor.generated.h"

//定义组播委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionStarted, APawn*, Pawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionUpdated, APawn*, Pawn);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInteractionEnded, APawn*, Pawn);

UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class REFORGE_API UComp_InteractionActor : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UComp_InteractionActor();

	//定义组播变量
	UPROPERTY(BlueprintAssignable, Category = "Interaction",meta = (DisplayName = "当交互开始时"))
	FOnInteractionStarted OnInteractionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Interaction",meta = (DisplayName = "当交互进行时"))
	FOnInteractionUpdated OnInteractionUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Interaction",meta = (DisplayName = "当交互结束时"))
	FOnInteractionEnded OnInteractionEnded;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction",meta = (DisplayName = "是否长按检测"))
	bool bLongPressing=false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction",meta = (DisplayName = "长按触发时间"))
	float LongPressingTriggerTime=3.0f;

	//是否已完成交互
	bool bInteractionCompleted=false;

	//记录按下时间
	float StartTime=0.0f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//**
	//****分发事件
	//**

	//事件：交互前
	UFUNCTION(BlueprintNativeEvent, Category = "Interaction")
	void InteractionStarted(APawn* Pawn);

	//事件：交互中
	UFUNCTION(BlueprintNativeEvent, Category = "Interaction")
	void InteractionUpdated(APawn* Pawn);

	//事件：交互结束
	UFUNCTION(BlueprintNativeEvent, Category = "Interaction")
	void InteractionEnded(APawn* Pawn);
};
