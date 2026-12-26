// Fill out your copyright notice in the Description page of Project Settings.


#include "Cores/ReforgeCharacterBase.h"
#include "Cores/ReforgePlayerStateBase.h"  // 需要用到自定义的 PlayerState 获取 ASC

AReforgeCharacterBase::AReforgeCharacterBase()
{
	// 允许每帧 Tick（不需要可关闭以节省性能）
	PrimaryActorTick.bCanEverTick = true;
}

void AReforgeCharacterBase::BeginPlay()
{
	// 必须调用父类，否则 CharacterMovement 等基础组件不会初始化
	Super::BeginPlay();
}

void AReforgeCharacterBase::Tick(float DeltaTime)
{
	// 必须调用父类，否则移动组件不会更新
	Super::Tick(DeltaTime);
}

void AReforgeCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// 父类无实际逻辑，但也保持调用习惯
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

// ==================== GAS 初始化 ====================

// 服务端：Controller 接管此角色时调用
void AReforgeCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// NewController 为空说明角色被"放弃控制"，跳过初始化
	if (NewController)
	{
		// 从 PlayerState 获取 ASC 并初始化
		InitAbilityActorInfo();

		Init();
	}
}

// 客户端：PlayerState 通过网络复制到达客户端时调用
// 客户端不走 PossessedBy（Controller 在服务端才 Possess），
// 所以需要在这里完成客户端的 ASC 初始化
void AReforgeCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	// 从 PlayerState 获取 ASC 并初始化
	InitAbilityActorInfo();

	Init();
}


//InitAbilityActorInfo
void AReforgeCharacterBase::InitAbilityActorInfo()
{
	if (AReforgePlayerStateBase* PS = GetPlayerState<AReforgePlayerStateBase>())
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("ASC组件初始化：成功"));
		PS->GetAbilitySystemComponent()->InitAbilityActorInfo(PS, this);
	}
}
