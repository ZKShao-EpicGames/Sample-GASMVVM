// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/GASMVVMPawn.h"
#include "AbilitySystemComponent.h"
#include "AttributeSets/HealthAttributeSet.h"
#include "Items/InventoryComponent.h"
#include "Characters/PawnStateViewModel.h"
#include "Items/InventoryViewModel.h"
#include "Items/ItemViewModel.h"
#include "GameplayEffects/ActiveGameplayEffectsViewModel.h"
#include "GameplayEffects/GameplayEffectViewModel.h"
#include "Items/ItemDataAsset.h"
#include "GameplayEffects/GameplayEffectUIData_IconAndText.h"
#include "GameplayEffect.h" // FActiveGameplayEffect, FGameplayEffectSpec, FGameplayEffectQuery, UGameplayEffect
#include "Algo/StableSort.h"

AGASMVVMPawn::AGASMVVMPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	// Creating the attribute set as a subobject registers it with the ASC automatically.
	HealthSet = CreateDefaultSubobject<UHealthAttributeSet>(TEXT("HealthSet"));

	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
}

UAbilitySystemComponent* AGASMVVMPawn::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

void AGASMVVMPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// Create the viewmodels here, before any BeginPlay runs. BP_Pawn's Event BeginPlay
	// fires inside Super::BeginPlay() below, so the HUD can already pull these via the
	// getters and inject them. Values are seeded in BeginPlay and pushed via FieldNotify.
	PawnStateVM = NewObject<UPawnStateViewModel>(this);
	InventoryVM = NewObject<UInventoryViewModel>(this);
	ActiveGameplayEffectsVM = NewObject<UActiveGameplayEffectsViewModel>(this);
}

void AGASMVVMPawn::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystem)
	{
		AbilitySystem->InitAbilityActorInfo(this, this);

		// Seed MaxHealth first so any later clamp has a valid ceiling.
		AbilitySystem->SetNumericAttributeBase(UHealthAttributeSet::GetMaxHealthAttribute(), DefaultMaxHealth);
		AbilitySystem->SetNumericAttributeBase(UHealthAttributeSet::GetHealthAttribute(), DefaultMaxHealth);
	}

	if (Inventory && InventoryVM)
	{
		// Watch the inventory model and rebuild the viewmodel's item list on change.
		// The viewmodel stays component-unaware; this pawn does the model->VM mapping.
		Inventory->OnInventoryChanged.AddDynamic(this, &AGASMVVMPawn::RebuildInventoryViewModel);
		RebuildInventoryViewModel();
	}

	if (AbilitySystem && PawnStateVM)
	{
		// Seed the viewmodel from current attribute values so the HUD is correct on first paint.
		PawnStateVM->SetMaxHealth(AbilitySystem->GetNumericAttribute(UHealthAttributeSet::GetMaxHealthAttribute()));
		PawnStateVM->SetHealth(AbilitySystem->GetNumericAttribute(UHealthAttributeSet::GetHealthAttribute()));

		// Watch future changes and forward them to the viewmodel. The viewmodel stays
		// GAS-unaware; this pawn is the only place that knows about attributes.
		AbilitySystem->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetHealthAttribute()).AddUObject(this, &AGASMVVMPawn::HandleHealthChanged);
		AbilitySystem->GetGameplayAttributeValueChangeDelegate(UHealthAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &AGASMVVMPawn::HandleMaxHealthChanged);
	}

	if (AbilitySystem && ActiveGameplayEffectsVM)
	{
		// Active-effect add/remove are plain multicasts on the ASC; rebuild on either.
		AbilitySystem->OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(this, &AGASMVVMPawn::HandleGameplayEffectAdded);
		AbilitySystem->OnAnyGameplayEffectRemovedDelegate().AddUObject(this, &AGASMVVMPawn::HandleGameplayEffectRemoved);
		RebuildActiveGameplayEffectsViewModel();
	}
}

void AGASMVVMPawn::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
	if (PawnStateVM)
	{
		PawnStateVM->SetHealth(Data.NewValue);
	}
}

void AGASMVVMPawn::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	if (PawnStateVM)
	{
		PawnStateVM->SetMaxHealth(Data.NewValue);
	}
}

void AGASMVVMPawn::RebuildInventoryViewModel()
{
	if (!Inventory || !InventoryVM)
	{
		return;
	}

	const TArray<FInventoryEntry>& Entries = Inventory->GetEntries();

	TArray<TObjectPtr<UItemViewModel>> NewItems;
	NewItems.Reserve(Entries.Num());

	// Ids still present this pass; anything left out gets dropped from the map below.
	TSet<FName> LiveIds;
	LiveIds.Reserve(Entries.Num());

	for (const FInventoryEntry& Entry : Entries)
	{
		if (!Entry.Item)
		{
			continue;
		}

		const FName ItemId = Entry.Item->ItemId;
		LiveIds.Add(ItemId);

		// Reuse the existing viewmodel for this item if we have one, so its entry
		// widget survives across refreshes. Static fields are set only on creation.
		TObjectPtr<UItemViewModel>& ItemVM = ItemViewModelsById.FindOrAdd(ItemId);
		if (!ItemVM)
		{
			ItemVM = NewObject<UItemViewModel>(InventoryVM);
			ItemVM->SetIcon(Entry.Item->Icon);
			ItemVM->SetName(Entry.Item->Name);
			ItemVM->SetDescription(Entry.Item->Description);
		}

		// SetCount broadcasts only the Count field, and only if it actually changed,
		// so a count bump updates one row in place.
		ItemVM->SetCount(Entry.Count);

		NewItems.Add(ItemVM);
	}

	// Forget viewmodels for items no longer held.
	for (auto It = ItemViewModelsById.CreateIterator(); It; ++It)
	{
		if (!LiveIds.Contains(It.Key()))
		{
			It.RemoveCurrent();
		}
	}

	// The array compares equal when only counts changed (same VM pointers, same order),
	// so SetItems won't re-fire and the ListView is left untouched. On add/remove it
	// re-fires, but unchanged rows keep their pointers and Slate reuses their widgets.
	InventoryVM->SetItems(NewItems);
}

void AGASMVVMPawn::HandleGameplayEffectAdded(UAbilitySystemComponent* Source, const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle)
{
	// Listen for stack changes on this specific active effect. The delegate is owned by
	// the active effect, so it's cleaned up automatically when the effect is removed.
	if (AbilitySystem)
	{
		if (FOnActiveGameplayEffectStackChange* StackChanged = AbilitySystem->OnGameplayEffectStackChangeDelegate(Handle))
		{
			StackChanged->AddUObject(this, &AGASMVVMPawn::HandleGameplayEffectStackChanged);
		}
	}

	RebuildActiveGameplayEffectsViewModel();
}

void AGASMVVMPawn::HandleGameplayEffectRemoved(const FActiveGameplayEffect& RemovedEffect)
{
	RebuildActiveGameplayEffectsViewModel();
}

void AGASMVVMPawn::HandleGameplayEffectStackChanged(FActiveGameplayEffectHandle Handle, int32 NewStackCount, int32 PreviousStackCount)
{
	// Rebuild reuses the existing VM for this handle and SetStackCount only broadcasts
	// the changed field, so just this row's StackCount updates in place.
	RebuildActiveGameplayEffectsViewModel();
}

void AGASMVVMPawn::RebuildActiveGameplayEffectsViewModel()
{
	if (!AbilitySystem || !ActiveGameplayEffectsVM)
	{
		return;
	}

	// Empty query matches all active effects.
	const TArray<FActiveGameplayEffectHandle> Handles = AbilitySystem->GetActiveEffects(FGameplayEffectQuery());

	TArray<TObjectPtr<UGameplayEffectViewModel>> NewEffects;
	NewEffects.Reserve(Handles.Num());

	TSet<FActiveGameplayEffectHandle> LiveHandles;
	LiveHandles.Reserve(Handles.Num());

	for (const FActiveGameplayEffectHandle& Handle : Handles)
	{
		const FActiveGameplayEffect* ActiveGE = AbilitySystem->GetActiveGameplayEffect(Handle);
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
		EffectVM->SetStackCount(AbilitySystem->GetCurrentStackCount(Handle));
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

void AGASMVVMPawn::ApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> EffectClass, float Level)
{
	if (!AbilitySystem || !EffectClass)
	{
		return;
	}

	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);

	const FGameplayEffectSpecHandle SpecHandle = AbilitySystem->MakeOutgoingSpec(EffectClass, Level, Context);
	if (SpecHandle.IsValid())
	{
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

void AGASMVVMPawn::ApplyHealthDelta(float Delta)
{
	if (!AbilitySystem)
	{
		return;
	}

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

void AGASMVVMPawn::GiveItem(UItemDataAsset* Item, int32 Count)
{
	if (Inventory)
	{
		Inventory->AddItem(Item, Count);
	}
}

void AGASMVVMPawn::TakeItem(UItemDataAsset* Item, int32 Count)
{
	if (Inventory)
	{
		Inventory->RemoveItem(Item, Count);
	}
}
