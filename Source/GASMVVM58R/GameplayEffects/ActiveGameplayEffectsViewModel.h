// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "ActiveGameplayEffectsViewModel.generated.h"

class UGameplayEffectViewModel;

/**
 * Pure presentation model for the active gameplay effects list. Mirrors
 * UInventoryViewModel: just the list the HUD ListView binds to; the AbilitySystemComponent
 * builds the per-effect viewmodels and pushes them in.
 */
UCLASS(BlueprintType)
class GASMVVM58R_API UActiveGameplayEffectsViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	TArray<TObjectPtr<UGameplayEffectViewModel>> GetEffects() const { return Effects; }
	void SetEffects(const TArray<TObjectPtr<UGameplayEffectViewModel>>& NewValue);

private:
	// Bound to the effects ListView's item source.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "GameplayEffects", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<UGameplayEffectViewModel>> Effects;
};
