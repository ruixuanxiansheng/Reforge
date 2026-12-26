// Fill out your copyright notice in the Description page of Project Settings.


#include "Comps/Comp_AIPerception.h"

//函数：设置视觉范围
void UComp_AIPerception::SetSightRange(float SightRange, float LoseSightRange)
{
	FAISenseID Id=UAISense::GetSenseID(UAISense_Sight::StaticClass());
    if(Id.IsValid()){
        UAISenseConfig_Sight* SightConfig=Cast<UAISenseConfig_Sight>(this->GetSenseConfig(Id));
        if(SightConfig){
            SightConfig->SightRadius=SightRange;
            SightConfig->LoseSightRadius=LoseSightRange;
            this->RequestStimuliListenerUpdate();
        }
    }
}

//函数：设置视觉角度
void UComp_AIPerception::SetSightAngle(float SightAngle)
{
	FAISenseID Id=UAISense::GetSenseID(UAISense_Sight::StaticClass());
    if(Id.IsValid()){
        UAISenseConfig_Sight* SightConfig=Cast<UAISenseConfig_Sight>(this->GetSenseConfig(Id));
        if(SightConfig){
            SightConfig->PeripheralVisionAngleDegrees=SightAngle;
            this->RequestStimuliListenerUpdate();
        }
    }
}

//函数：设置听觉范围
void UComp_AIPerception::SetHearingRange(float HearingRange)
{
	FAISenseID Id=UAISense::GetSenseID(UAISense_Hearing::StaticClass());
    if(Id.IsValid()){
        UAISenseConfig_Hearing* HearingConfig=Cast<UAISenseConfig_Hearing>(this->GetSenseConfig(Id));
        if(HearingConfig){
            HearingConfig->HearingRange=HearingRange;
            this->RequestStimuliListenerUpdate();
        }
    }
}
