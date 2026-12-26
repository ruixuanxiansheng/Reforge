// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"       // 玩家状态的基类
#include "AbilitySystemComponent.h"          // GAS 技能系统核心组件
#include "AbilitySystemInterface.h"          // GAS 接口 — 要求实现 GetAbilitySystemComponent()
#include "Comps/Comp_Inventory.h"
#include "ReforgePlayerStateBase.generated.h"

/**
 * 自定义玩家状态：
 * - 继承自 APlayerState（玩家数据容器，服务端创建，自动复制到客户端）
 * - 实现 IAbilitySystemInterface（对外提供 ASC 的访问入口）
 */
UCLASS()
class REFORGE_API AReforgePlayerStateBase : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AReforgePlayerStateBase();

	// --- GAS 接口 ---
	// 实现 IAbilitySystemInterface，外部可通过此函数获取 ASC
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "背包")
	// UComp_Inventory* Comp_Inventory;

protected:
	// ASC 是 GAS 的大脑：管理技能授予、效果应用、属性变化
	// 放在 PlayerState 上而非 Character 上，因为玩家死亡时 Character 会销毁
	// 但 PlayerState 不销毁，技能和属性不会丢失
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "角色技能与属性")
	UAbilitySystemComponent* ASC;

};
