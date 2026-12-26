// Fill out your copyright notice in the Description page of Project Settings.


#include "Cores/ReforgePlayerStateBase.h"

AReforgePlayerStateBase::AReforgePlayerStateBase()
{
	// 允许每帧执行 Tick（目前未使用，后续可能需要）
	PrimaryActorTick.bCanEverTick = true;

	// 创建 ASC 子对象，生命周期绑定到 PlayerState
	// TEXT("ASC") 是这个组件的内部名称，调试时可以在编辑器 Details 面板看到
	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));

	if (ASC)
	{
		// 启用网络复制：服务端 ASC 的状态变化会同步到客户端
		ASC->SetIsReplicated(true);

		// Mixed 模式：
		//   - 拥有者的客户端 → 收到完整的 GameplayEffect 信息（如"你被扣了20血"）
		//   - 其他旁观客户端 → 只收到精简结果（如"他的血量变了"）
		//   这是玩家角色的推荐模式，性能与功能的最佳平衡
		ASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	}


	//Comp_Inventory = CreateDefaultSubobject<UComp_Inventory>(TEXT("背包组件"));
}

// 实现 GAS 接口 — 外部通过 GetAbilitySystemComponent() 即可拿到 ASC
// 例如：PS->GetAbilitySystemComponent()->ApplyGameplayEffectToSelf(...)
UAbilitySystemComponent* AReforgePlayerStateBase::GetAbilitySystemComponent() const
{
	return ASC;
}
