// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"  // UE 角色基类（自带骨骼模型、胶囊碰撞体、移动组件）
#include "Cores/ReforgePlayerStateBase.h"  // 自定义的 PlayerState，获取 ASC
#include "ReforgeCharacterBase.generated.h"

/**
 * 自定义角色基类 — 所有玩家和 NPC 角色的公共父类
 * 继承自 ACharacter：自带 CapsuleComponent、SkeletalMesh、CharacterMovement
 */
UCLASS()
class REFORGE_API AReforgeCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AReforgeCharacterBase();

protected:
	// 游戏开始或角色生成时调用（此时场景中其他 Actor 已就绪）
	virtual void BeginPlay() override;

public:
	// 每帧调用，DeltaTime = 距离上一帧的秒数
	virtual void Tick(float DeltaTime) override;

	// 绑定键盘/鼠标/手柄按键输入
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// --- GAS 相关 ---

	// 当 Controller 接管此角色时调用（服务端）
	// 在这里将 ASC 与 PlayerState（技能拥有者）和自身（技能表现者）绑定
	virtual void PossessedBy(AController* NewController) override;

	// 当 PlayerState 通过网络复制到达客户端时调用
	// 客户端也需要初始化 ASC，因为客户端没有执行 PossessedBy
	virtual void OnRep_PlayerState() override;

	//InitAbilityActorInfo()
	void InitAbilityActorInfo();

	UFUNCTION(BlueprintImplementableEvent)
	void Init();
};
