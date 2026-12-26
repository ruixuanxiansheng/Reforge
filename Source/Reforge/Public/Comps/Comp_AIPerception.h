// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Comp_AIPerception.generated.h"

/**
 *
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )

class REFORGE_API UComp_AIPerception : public UAIPerceptionComponent
{
	GENERATED_BODY()

	public:
	//函数：设置视觉范围
	UFUNCTION(BlueprintCallable, Category = "AI|Perception")
	void SetSightRange(float SightRange, float LoseSightRange);
	//函数：设置视觉角度
	UFUNCTION(BlueprintCallable, Category = "AI|Perception")
	void SetSightAngle(float SightAngle);
    //函数：设置听觉范围
	UFUNCTION(BlueprintCallable, Category = "AI|Perception")
	void SetHearingRange(float HearingRange);
};
