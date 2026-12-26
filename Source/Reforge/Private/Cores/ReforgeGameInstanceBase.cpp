// Fill out your copyright notice in the Description page of Project Settings.


#include "Cores/ReforgeGameInstanceBase.h"
#include "Misc/PackageName.h"

//DebugUI
void UReforgeGameInstanceBase::DebugUI(FString StringArg)
{
    if(StringArg.ToLower().Equals("npcpool")){

        // The private debug widget is optional in the public project.
        if (!FPackageName::DoesPackageExist(TEXT("/Game/0_/UI/调试/WBP_Debug")))
        {
            return;
        }
        UClass* WidgetClass = StaticLoadClass(UUserWidget::StaticClass(), nullptr, TEXT("/Game/0_/UI/调试/WBP_Debug.WBP_Debug_C"));
        if(WidgetDebug){
            if(WidgetDebug->IsInViewport()){
                WidgetDebug->RemoveFromParent();
            }
            else{
                WidgetDebug->AddToViewport();
            }
        }

        if(!WidgetDebug){
            if(WidgetClass){
                WidgetDebug = CreateWidget<UUserWidget>(this, WidgetClass);
                if (!WidgetDebug) return;
                WidgetDebug->AddToViewport();
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("DebugUI function called!"));
            }
        }
    }
}
