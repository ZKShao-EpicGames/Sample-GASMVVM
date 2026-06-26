// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/GASMVVMAbilitySystemComponent.h"
#include "GameplayEffects/ActiveGameplayEffectsViewModel.h"
#include "GameplayEffects/GameplayEffectViewModel.h"
#include "GameplayEffects/GameplayEffectUIData_IconAndText.h"
#include "GameplayEffect.h" // FActiveGameplayEffect, FGameplayEffectSpec, FGameplayEffectQuery, UGameplayEffect
#include "Algo/StableSort.h"

void UGASMVVMAbilitySystemComponent::InitializeComponent()
{
	Super::InitializeComponent();

	// Create the effects viewmodel here, before any BeginPlay runs, so the HUD can already pull
	// it (via the pawn's getter) and inject it.
	ActiveGameplayEffectsVM = NewObject<UActiveGameplayEffectsViewModel>(this);

	// Wire the active-effects bridge. These ASC delegates exist independent of the actor info
	// handshake, so binding them here (rather than in InitAbilityActorInfo) is safe.
	OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(this, &UGASMVVMAbilitySystemComponent::HandleGameplayEffectAdded);
	OnAnyGameplayEffectRemovedDelegate().AddUObject(this, &UGASMVVMAbilitySystemComponent::HandleGameplayEffectRemoved);
	RebuildActiveGameplayEffectsViewModel();
}

void UGASMVVMAbilitySystemComponent::HandleGameplayEffectAdded(UAbilitySystemComponent* Source, const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle)
{
	// Listen for stack changes on this specific active effect. The delegate is owned by
	// the active effect, so it's cleaned up automatically when the effect is removed.
	if (FOnActiveGameplayEffectStackChange* StackChanged = OnGameplayEffectStackChangeDelegate(Handle))
	{
		StackChanged->AddUObject(this, &UGASMVVMAbilitySystemComponent::HandleGameplayEffectStackChanged);
	}

	RebuildActiveGameplayEffectsViewModel();
}

void UGASMVVMAbilitySystemComponent::HandleGameplayEffectRemoved(const FActiveGameplayEffect& RemovedEffect)
{
	RebuildActiveGameplayEffectsViewModel();
}

void UGASMVVMAbilitySystemComponent::HandleGameplayEffectStackChanged(FActiveGameplayEffectHandle Handle, int32 NewStackCount, int32 PreviousStackCount)
{
	// Rebuild reuses the existing VM for this handle and SetStackCount only broadcasts
	// the changed field, so just this row's StackCount updates in place.
	RebuildActiveGameplayEffectsViewModel();
}

void UGASMVVMAbilitySystemComponent::RebuildActiveGameplayEffectsViewModel()
{
	// Empty query matches all active effects.
	const TArray<FActiveGameplayEffectHandle> Handles = GetActiveEffects(FGameplayEffectQuery());

	TArray<TObjectPtr<UGameplayEffectViewModel>> NewEffects;
	NewEffects.Reserve(Handles.Num());

	TSet<FActiveGameplayEffectHandle> LiveHandles;
	LiveHandles.Reserve(Handles.Num());

	for (const FActiveGameplayEffectHandle& Handle : Handles)
	{
		const FActiveGameplayEffect* ActiveGE = GetActiveGameplayEffect(Handle);
		if (!ActiveGE)
		{
			continue;
		}

		// Only surface effects that carry our icon-and-text UI data component; others
		// (damage GEs, internal cooldowns, etc.) are skipped so the list stays HUD-relevant.
		const UGameplayEffect* Def = ActiveGE->Spec.Def;
		const UGameplayEffectUIData_IconAndText* UIData = Def ? Def->FindComponent<UGameplayEffectUIData_IconAndText>() : nullptr;
		if (!UIData)
		{
			continue;
		}

		LiveHandles.Add(Handle);

		// Reuse the VM for this active effect across refreshes (stable identity by handle),
		// so only stack-count changes update a row in place. Static display data is set once.
		TObjectPtr<UGameplayEffectViewModel>& EffectVM = EffectViewModelsByHandle.FindOrAdd(Handle);
		if (!EffectVM)
		{
			EffectVM = NewObject<UGameplayEffectViewModel>(ActiveGameplayEffectsVM);
			EffectVM->SetIcon(UIData->Icon);
			EffectVM->SetName(UIData->Name);
			EffectVM->SetDescription(UIData->Description);
			EffectVM->SetPositiveType(UIData->PositiveType);
		}
		EffectVM->SetStackCount(GetCurrentStackCount(Handle));
		EffectVM->InitDuration(ActiveGE->GetDuration(), ActiveGE->StartWorldTime);
		NewEffects.Add(EffectVM);
	}

	// Forget VMs for effects that are no longer active.
	for (auto It = EffectViewModelsByHandle.CreateIterator(); It; ++It)
	{
		if (!LiveHandles.Contains(It.Key()))
		{
			It.RemoveCurrent();
		}
	}

	// Group rows by how they read to the player: Neutral, then Positive, then Negative.
	// Explicit rank so the display order doesn't depend on the enum's declaration order.
	// Stable so same-category rows keep their relative order and the ListView doesn't churn.
	auto PositivityRank = [](const TObjectPtr<UGameplayEffectViewModel>& VM)
	{
		switch (VM->GetPositiveType())
		{
		case EGameplayEffectPositiveType::Neutral:  return 0;
		case EGameplayEffectPositiveType::Positive: return 1;
		case EGameplayEffectPositiveType::Negative: return 2;
		default:                                    return 3;
		}
	};
	Algo::StableSortBy(NewEffects, PositivityRank);

	ActiveGameplayEffectsVM->SetEffects(NewEffects);
}
