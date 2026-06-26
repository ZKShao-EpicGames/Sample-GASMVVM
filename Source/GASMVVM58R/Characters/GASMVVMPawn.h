// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AbilitySystemInterface.h"
#include "GASMVVMPawn.generated.h"

class UGASMVVMAbilitySystemComponent;
class UAbilitySystemComponent;
class UHealthAttributeSet;
class UInventoryComponent;
class UHealthViewModel;
class UInventoryViewModel;
class UActiveGameplayEffectsViewModel;
struct FOnAttributeChangeData;

/**
 * Minimal pawn base. It owns the health attribute set + health viewmodel (the pawn is the
 * health<->viewmodel adapter), a specialized AbilitySystemComponent that manages the active
 * GameplayEffects viewmodel, and an InventoryComponent that manages the inventory viewmodel.
 * The pawn drives the GAS handshake and seeds attributes from the curve table. Reparent
 * BP_Pawn to this to keep the Blueprint work.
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

	// The HUD widget binds to these. Health is owned here; the other two forward to the
	// components that own them.
	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UHealthViewModel* GetHealthViewModel() const { return HealthVM; }

	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UInventoryViewModel* GetInventoryViewModel() const;

	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UActiveGameplayEffectsViewModel* GetActiveGameplayEffectsViewModel() const;

	// --- Health test hooks: bind these to input keys to drive the HUD live. ---

	// Additive change to Health (negative damages, positive heals).
	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Health")
	void ApplyHealthDelta(float Delta);

	// Positive-amount convenience wrappers (nicer to bind to a key than remembering to negate).
	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Health")
	void ApplyDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "GASMVVM|Health")
	void ApplyHeal(float Amount);

protected:
	// The health viewmodel + attribute seeding happen here (before any BeginPlay) so the HUD
	// can pull the health viewmodel via the getter. This is where the pawn drives the GAS handshake.
	virtual void PostInitializeComponents() override;

	// The pawn owns the health<->viewmodel bridge: it watches the attributes and pushes the
	// new values into the (GAS-unaware) viewmodel.
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UGASMVVMAbilitySystemComponent> AbilitySystem;

	UPROPERTY()
	TObjectPtr<UHealthAttributeSet> HealthSet;

	UPROPERTY()
	TObjectPtr<UHealthViewModel> HealthVM;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventoryComponent> Inventory;
};
