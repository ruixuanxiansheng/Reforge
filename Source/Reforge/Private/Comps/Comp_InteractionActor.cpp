// Fill out your copyright notice in the Description page of Project Settings.


#include "Comps/Comp_InteractionActor.h"

// Sets default values for this component's properties
UComp_InteractionActor::UComp_InteractionActor()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UComp_InteractionActor::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UComp_InteractionActor::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

//事件：交互前
void UComp_InteractionActor::InteractionStarted_Implementation(APawn* Pawn){
	OnInteractionStarted.Broadcast(Pawn);
	if(bLongPressing){
		bInteractionCompleted=false;
		//记录按下游戏时间
		StartTime=GetWorld()->GetTimeSeconds();
	}
}

//事件：交互中
void UComp_InteractionActor::InteractionUpdated_Implementation(APawn* Pawn){

	if(bLongPressing){
		if(!bInteractionCompleted){
			if(GetWorld()->GetTimeSeconds()-StartTime>=LongPressingTriggerTime){
				InteractionEnded(Pawn);
				bInteractionCompleted=true;
			}
		}
	}
	else{
		OnInteractionUpdated.Broadcast(Pawn);
	}
}

//事件：交互结束
void UComp_InteractionActor::InteractionEnded_Implementation(APawn* Pawn){
	if(!bLongPressing){
		OnInteractionEnded.Broadcast(Pawn);
	}
	else{
		if(bInteractionCompleted){
			OnInteractionEnded.Broadcast(Pawn);
		}
	}
}
