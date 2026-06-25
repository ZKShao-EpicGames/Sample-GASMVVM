// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/PawnStateViewModel.h"

void UPawnStateViewModel::SetHealth(float NewValue)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(Health, NewValue))
	{
		// Health feeds the derived percentage and text, so notify those too.
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthText);
	}
}

void UPawnStateViewModel::SetMaxHealth(float NewValue)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(MaxHealth, NewValue))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthText);
	}
}

float UPawnStateViewModel::GetHealthPercent() const
{
	return MaxHealth > 0.f ? Health / MaxHealth : 0.f;
}

FText UPawnStateViewModel::GetHealthText() const
{
	return FText::Format(
		NSLOCTEXT("PawnState", "HealthText", "{0} / {1}"),
		FText::AsNumber(FMath::RoundToInt(Health)),
		FText::AsNumber(FMath::RoundToInt(MaxHealth)));
}
