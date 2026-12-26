// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
//添加widget模块以支持UMG功能
#include "Blueprint/UserWidget.h"
#include "ReforgeGameInstanceBase.generated.h"

/**
 *
 */
UCLASS()
class REFORGE_API UReforgeGameInstanceBase : public UGameInstance
{
	GENERATED_BODY()
	protected:
	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> WidgetDebug = nullptr;

	public:
	UFUNCTION(Exec)
	void DebugUI(FString StringArg);
};
