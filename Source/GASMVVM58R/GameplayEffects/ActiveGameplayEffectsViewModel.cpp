// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayEffects/ActiveGameplayEffectsViewModel.h"
#include "GameplayEffects/GameplayEffectViewModel.h"

void UActiveGameplayEffectsViewModel::SetEffects(const TArray<TObjectPtr<UGameplayEffectViewModel>>& NewValue)
{
	// One broadcast for the whole array; the ListView re-syncs its entries.
	UE_MVVM_SET_PROPERTY_VALUE(Effects, NewValue);
}
