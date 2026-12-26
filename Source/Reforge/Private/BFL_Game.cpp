// Fill out your copyright notice in the Description page of Project Settings.


#include "BFL_Game.h"

/**
 * 获取标签最后一级名称
 * 说明：将标签转化为字符串，再将该字符串进行分割，并返回分割后的最后一个字符串
 */

FString UBFL_Game::GetTagLastName(FGameplayTag Tag)
{
    FString TagString = Tag.ToString();
    TArray<FString> TagParts;
    TagString.ParseIntoArray(TagParts, TEXT("."));
    if (TagParts.Num() > 0)
    {
        return TagParts.Last();
    }
    return FString();
}
