// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/ItemViewModel.h"

void UItemViewModel::SetIcon(UTexture2D* NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Icon, NewValue);
}

void UItemViewModel::SetName(FText NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Name, NewValue);
}

void UItemViewModel::SetDescription(FText NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Description, NewValue);
}

void UItemViewModel::SetCount(int32 NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Count, NewValue);
}
