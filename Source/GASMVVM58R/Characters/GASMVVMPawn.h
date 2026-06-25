// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AbilitySystemInterface.h"
#include "ActiveGameplayEffectHandle.h" // FActiveGameplayEffectHandle TMap key
#include "Items/ItemViewModel.h" // complete type needed for TMap<FName, TObjectPtr<UItemViewModel>> UPROPERTY
#include "GameplayEffects/GameplayEffectViewModel.h" // complete type for TMap<..., TObjectPtr<UGameplayEffectViewModel>> UPROPERTY
#include "GASMVVMPawn.generated.h"

class UAbilitySystemComponent;
class UHealthAttributeSet;
class UInventoryComponent;
class UPawnStateViewModel;
class UInventoryViewModel;
class UActiveGameplayEffectsViewModel;
class UItemDataAsset;
class UGameplayEffect;
struct FOnAttributeChangeData;
struct FGameplayEffectSpec;
struct FActiveGameplayEffect;

/**
 * Minimal pawn base that owns the GAS AbilitySystemComponent + HealthAttributeSet
 * and an InventoryComponent. Reparent BP_Pawn to this to keep the Blueprint work.
 */
UCLASS()
class GASMVVM58R_API AGASMVVMPawn : public APawn, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AGASMVVMPawn();

	//~ IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UInventoryComponent* GetInventory() const { return Inventory; }

	// Viewmodels are created + initialized in BeginPlay; the HUD widget binds to these.
	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UPawnStateViewModel* GetPawnStateViewModel() const { return PawnStateVM; }

	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UInventoryViewModel* GetInventoryViewModel() const { return InventoryVM; }

	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UActiveGameplayEffectsViewModel* GetActiveGameplayEffectsViewModel() const { return ActiveGameplayEffectsVM; }

	// --- Phase F test hooks: bind these to input keys to drive the HUD live. ---

	// Additive change to Health (negative damages, positive heals).
	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Health")
	void ApplyHealthDelta(float Delta);

	// Positive-amount convenience wrappers (nicer to bind to a key than remembering to negate).
	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Health")
	void ApplyDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Health")
	void ApplyHeal(float Amount);

	// Add/remove items on the inventory model; the viewmodel + ListView follow automatically.
	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Inventory")
	void GiveItem(UItemDataAsset* Item, int32 Count = 1);

	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Inventory")
	void TakeItem(UItemDataAsset* Item, int32 Count = 1);

	// Applies a GameplayEffect to self so the effects list has something to show.
	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Effects")
	void ApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level = 1.f);

protected:
	// VMs are created here (before any BeginPlay) so the HUD can inject them safely.
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;

	// The pawn owns the GAS<->viewmodel bridge: it watches the attributes and
	// pushes the new values into the (GAS-unaware) viewmodel.
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);

	// Rebuilds the inventory viewmodel's item list from the component. Bound to
	// the component's OnInventoryChanged (must be a UFUNCTION for the dynamic delegate).
	UFUNCTION()
	void RebuildInventoryViewModel();

	// GAS<->viewmodel bridge for active effects. The ASC add/remove delegates are
	// plain (non-dynamic) multicasts, so these are bound with AddUObject.
	void HandleGameplayEffectAdded(UAbilitySystemComponent* Source, const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle);
	void HandleGameplayEffectRemoved(const FActiveGameplayEffect& RemovedEffect);
	// Add/Remove only fire when an active effect is created/destroyed; stack-count bumps
	// on an existing effect fire this per-effect delegate instead (bound on add).
	void HandleGameplayEffectStackChanged(FActiveGameplayEffectHandle Handle, int32 NewStackCount, int32 PreviousStackCount);

	// Rebuilds the effects viewmodel from the ASC's currently-active effects.
	void RebuildActiveGameplayEffectsViewModel();

	// Starting attribute values, editable per-Blueprint.
	UPROPERTY(EditDefaultsOnly, Category = "GAS")
	float DefaultMaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent> AbilitySystem;

	UPROPERTY()
	TObjectPtr<UHealthAttributeSet> HealthSet;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventoryComponent> Inventory;

	UPROPERTY()
	TObjectPtr<UPawnStateViewModel> PawnStateVM;

	UPROPERTY()
	TObjectPtr<UInventoryViewModel> InventoryVM;

	// Stable item-viewmodel identity, keyed by ItemId. Reusing the same VM across
	// refreshes lets Slate keep the matching ListView entry widget, and a count-only
	// change updates one row in place instead of rebuilding the list.
	UPROPERTY()
	TMap<FName, TObjectPtr<UItemViewModel>> ItemViewModelsById;

	UPROPERTY()
	TObjectPtr<UActiveGameplayEffectsViewModel> ActiveGameplayEffectsVM;

	// Stable effect-viewmodel identity, keyed by the active effect handle (same idea
	// as ItemViewModelsById): reuse rows so only stack-count changes update in place.
	UPROPERTY()
	TMap<FActiveGameplayEffectHandle, TObjectPtr<UGameplayEffectViewModel>> EffectViewModelsByHandle;
};
