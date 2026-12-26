// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "BFL_Game.generated.h"

/**
 *
 */
UCLASS()
class REFORGE_API UBFL_Game : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	/**
	 * 获取标签最后一级名称
	 * 说明：将标签转化为字符串，再将该字符串进行分割，并返回分割后的最后一个字符串
	 */
	UFUNCTION(BlueprintPure, Category = "Gameplay标签",meta =(DisplayName = "获取标签最后一级名称",BlueprintAutocast))
	static FString GetTagLastName(FGameplayTag Tag);
};
