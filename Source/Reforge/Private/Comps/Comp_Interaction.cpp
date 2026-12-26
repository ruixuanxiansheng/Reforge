// Fill out your copyright notice in the Description page of Project Settings.


#include "Comps/Comp_Interaction.h"

// Sets default values for this component's properties
UComp_Interaction::UComp_Interaction()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	OwnerPawn = Cast<APawn>(GetOwner());
}


// Called when the game starts
void UComp_Interaction::BeginPlay()
{
	Super::BeginPlay();



	StartInteractionTimer();

}


// Called every frame
void UComp_Interaction::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

//交互检测函数
void UComp_Interaction::PerformInteractionCheck(){
	if (OwnerPawn == nullptr) return;
	//命中结果数组
	TArray<FHitResult> HitResults;
	FVector StartLocation = OwnerPawn->GetActorLocation();
	FVector EndLocation = StartLocation + OwnerPawn->GetActorForwardVector() * InteractionRange;

	//忽略自身碰撞，避免扫到 Owner 的碰撞体
	//FCollisionQueryParams QueryParams;
	//QueryParams.AddIgnoredActor(OwnerPawn);

	bool bHit = GetWorld()->SweepMultiByObjectType(
		HitResults,
		StartLocation,
		EndLocation,
		FQuat::Identity,
		FCollisionObjectQueryParams(InteractionTraceChannel),
		FCollisionShape::MakeSphere(InteractionRadius)
		//QueryParams
	);

	if (bHit) {
		for (auto HitResult : HitResults) {
			if (HitResult.GetActor() != nullptr&&HitResult.GetActor()->GetComponentByClass<UComp_InteractionActor>()) {
				FInteractionCandidate NewCandidate;
				NewCandidate.Actor = HitResult.GetActor();
				NewCandidate.HitResult = HitResult;
				//计算得分
				CalculateScore(NewCandidate);
				InteractionCandidates.Add(NewCandidate);


				// InteractedActor = HitResult.GetActor();
				// OnInteractionChecked(HitResult.GetActor());
				// GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("检测到交互Actor: %s"), *HitResult.GetActor()->GetName()));

			}
		}

		//根据得分排序，选择得分最高的候选者作为交互对象
		if (InteractionCandidates.Num() > 0) {
			InteractionCandidates.Sort([](
			const FInteractionCandidate& A,
			const FInteractionCandidate& B)
			{ return A.Score > B.Score; });

			if(InteractedActor&&InteractedActor != InteractionCandidates[0].Actor){
				OnInteractionCheckEnded(InteractedActor);
			}
				InteractedActor = InteractionCandidates[0].Actor;
				OnInteractionChecked(InteractedActor);
				//清空候选者列表
				InteractionCandidates.Empty();
		}

	}
	else {
		if(InteractedActor){
			OnInteractionCheckEnded(InteractedActor);
			InteractedActor = nullptr;
		}
	}
}


//开始定时器
void UComp_Interaction::StartInteractionTimer(){
	GetWorld()->GetTimerManager().SetTimer(InteractionTimerHandle, this, &UComp_Interaction::PerformInteractionCheck, InteractionFrequency, true);
}

//停止计时器
void UComp_Interaction::StopInteractionTimer(){
	GetWorld()->GetTimerManager().ClearTimer(InteractionTimerHandle);
}

//交互位置得分计算函数
void UComp_Interaction::CalculateScore(FInteractionCandidate& Candidate){
	if(!Candidate.Actor||OwnerPawn==nullptr)return;

	//获取玩家位置和朝向
	FVector PlayerLocation = OwnerPawn->GetActorLocation();
	FVector PlayerDirection = OwnerPawn->GetActorForwardVector();

	//候选者命中位置
	FVector CandidateHitLocation = Candidate.HitResult.Location;

	//计算得分(距离越近得分越高)
	float Distance = FVector::Dist(PlayerLocation, CandidateHitLocation);
	float DistanceScore = FMath::Clamp(1.f - Distance / InteractionRange, 0.f, 1.f);

	//获取候选者方向
	FVector ToTarget = (CandidateHitLocation - PlayerLocation).GetSafeNormal();
	float DotProduct = FVector::DotProduct(PlayerDirection, ToTarget);

	Candidate.Score = DistanceScore*0.6f + DotProduct*0.4f;
}


	//输入事件：交互中
	void  UComp_Interaction::Server_Interacting_Implementation(){
		if(InteractedActor){
			OnInteractionUpdated(InteractedActor);
			InteractedActor->GetComponentByClass<UComp_InteractionActor>()->InteractionUpdated(OwnerPawn);
		}
	}

	//输入事件：开始交互
	void  UComp_Interaction::Server_StartInteraction_Implementation(){
		if(InteractedActor){
			OnInteractionStarted(InteractedActor);
			InteractedActor->GetComponentByClass<UComp_InteractionActor>()->InteractionStarted(OwnerPawn);
		}
	}

	//输入事件：结束交互
	void  UComp_Interaction::Server_EndInteraction_Implementation(){
		if(InteractedActor){
			OnInteractionEnded(InteractedActor);
			InteractedActor->GetComponentByClass<UComp_InteractionActor>()->InteractionEnded(OwnerPawn);
			InteractedActor = nullptr;
		}
	}
