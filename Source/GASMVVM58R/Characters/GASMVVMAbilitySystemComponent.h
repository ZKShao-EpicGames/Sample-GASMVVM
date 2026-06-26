// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "ActiveGameplayEffectHandle.h" // FActiveGameplayEffectHandle TMap key
#include "GameplayEffects/GameplayEffectViewModel.h" // complete type for TMap<..., TObjectPtr<UGameplayEffectViewModel>> UPROPERTY
#include "GASMVVMAbilitySystemComponent.generated.h"

class UActiveGameplayEffectsViewModel;
class UGameplayEffect;
struct FGameplayEffectSpec;
struct FActiveGameplayEffect;

/**
 * AbilitySystemComponent that bridges its active GameplayEffects into a viewmodel for the HUD.
 * It is health-agnostic: it makes no assumptions about which attributes or effects exist — it
 * surfaces every active effect that carries a UGameplayEffectUIData_IconAndText component. Pawn
 * vitals (health attribute set + viewmodel) live on the owning pawn, not here.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GASMVVM58R_API UGASMVVMAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	//~ UActorComponent
	// Creates the effects viewmodel (before any BeginPlay, so the HUD can pull it via the pawn)
	// and wires the active-effects bridge.
	virtual void InitializeComponent() override;

	// The HUD widget binds to this (the pawn forwards to it).
	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UActiveGameplayEffectsViewModel* GetActiveGameplayEffectsViewModel() const { return ActiveGameplayEffectsVM; }

protected:
	// GAS<->viewmodel bridge for active effects. The ASC add/remove delegates are
	// plain (non-dynamic) multicasts, so these are bound with AddUObject.
	void HandleGameplayEffectAdded(UAbilitySystemComponent* Source, const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle);
	void HandleGameplayEffectRemoved(const FActiveGameplayEffect& RemovedEffect);
	// Add/Remove only fire when an active effect is created/destroyed; stack-count bumps
	// on an existing effect fire this per-effect delegate instead (bound on add).
	void HandleGameplayEffectStackChanged(FActiveGameplayEffectHandle Handle, int32 NewStackCount, int32 PreviousStackCount);

	// Rebuilds the effects viewmodel from the currently-active effects.
	void RebuildActiveGameplayEffectsViewModel();

	UPROPERTY()
	TObjectPtr<UActiveGameplayEffectsViewModel> ActiveGameplayEffectsVM;

	// Stable effect-viewmodel identity, keyed by the active effect handle: reuse rows so
	// only stack-count changes update in place and the ListView doesn't churn.
	UPROPERTY()
	TMap<FActiveGameplayEffectHandle, TObjectPtr<UGameplayEffectViewModel>> EffectViewModelsByHandle;
};
