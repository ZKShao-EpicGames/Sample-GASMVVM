// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/GASMVVMPawn.h"
#include "Characters/GASMVVMAbilitySystemComponent.h"
#include "AttributeSets/HealthViewModel.h"
#include "AttributeSets/HealthAttributeSet.h"
#include "Items/InventoryComponent.h"
#include "AbilitySystemGlobals.h"
#include "GameplayAbilitiesModule.h"

AGASMVVMPawn::AGASMVVMPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	// Specialized ASC: manages the active GameplayEffects viewmodel (health-agnostic).
	AbilitySystem = CreateDefaultSubobject<UGASMVVMAbilitySystemComponent>(TEXT("AbilitySystem"));

	// Health attribute set is owned by the pawn so the ASC auto-detects it as a spawned attribute.
	HealthSet = CreateDefaultSubobject<UHealthAttributeSet>(TEXT("HealthSet"));

	// Inventory component: owns the inventory model + inventory<->viewmodel bridge.
	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
}

UAbilitySystemComponent* AGASMVVMPawn::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

void AGASMVVMPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// Health viewmodel lives on the pawn; created before any BeginPlay so the HUD can pull it.
	HealthVM = NewObject<UHealthViewModel>(this);

	// Setup ASC: make it aware of this as owner and avatar, and prompt it to resolve the (player) controller.
	AbilitySystem->InitAbilityActorInfo(this, this);

	// Listen to health changes to update view model
	AbilitySystem->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetHealthAttribute()).AddUObject(this, &AGASMVVMPawn::HandleHealthChanged);
	AbilitySystem->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &AGASMVVMPawn::HandleMaxHealthChanged);

	// Initialize attribute defaults from the defaults curve table
	IGameplayAbilitiesModule::Get().GetAbilitySystemGlobals()->GetAttributeSetInitter()->InitAttributeSetDefaults(AbilitySystem, FName("MVVMPawn"), 1, /*bInitialInit=*/true);
}

void AGASMVVMPawn::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
	HealthVM->SetHealth(Data.NewValue);
}

void AGASMVVMPawn::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	HealthVM->SetMaxHealth(Data.NewValue);
}

UInventoryViewModel* AGASMVVMPawn::GetInventoryViewModel() const
{
	return Inventory->GetInventoryViewModel();
}

UActiveGameplayEffectsViewModel* AGASMVVMPawn::GetActiveGameplayEffectsViewModel() const
{
	return AbilitySystem->GetActiveGameplayEffectsViewModel();
}

void AGASMVVMPawn::ApplyHealthDelta(float Delta)
{
	// Direct additive modification of the base value. Good enough for a test hook;
	// swap for an instant GameplayEffect when you want the "real" GAS damage path.
	AbilitySystem->ApplyModToAttribute(UHealthAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, Delta);
}

void AGASMVVMPawn::ApplyDamage(float Amount)
{
	ApplyHealthDelta(-Amount);
}

void AGASMVVMPawn::ApplyHeal(float Amount)
{
	ApplyHealthDelta(Amount);
}
