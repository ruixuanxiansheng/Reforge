// Fill out your copyright notice in the Description page of Project Settings.


#include "Comps/Comp_ResourceSpot.h"

// Sets default values for this component's properties
UComp_ResourceSpot::UComp_ResourceSpot()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UComp_ResourceSpot::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UComp_ResourceSpot::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
