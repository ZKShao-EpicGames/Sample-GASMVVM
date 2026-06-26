// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Items/ItemViewModel.h" // complete type needed for TMap<FName, TObjectPtr<UItemViewModel>> UPROPERTY
#include "InventoryComponent.generated.h"

class UItemDataAsset;
class UInventoryViewModel;

/** One stack of an item: the static data + how many are held. */
USTRUCT(BlueprintType)
struct FInventoryEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UItemDataAsset> Item = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 Count = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

/**
 * The "Model" for the inventory: holds the authoritative list of item stacks
 * and broadcasts when it changes. Knows nothing about UI or viewmodels.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GASMVVM58R_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	//~ UActorComponent
	// The viewmodel is created here (before any BeginPlay) so the HUD can pull it via the
	// pawn's getter, and OnInventoryChanged is wired to keep it in sync.
	virtual void InitializeComponent() override;

	// Add Count of Item; stacks onto an existing entry with the same ItemId.
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddItem(UItemDataAsset* Item, int32 Count = 1);

	// Remove up to Count of Item; drops the stack when it hits zero.
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void RemoveItem(UItemDataAsset* Item, int32 Count = 1);

	const TArray<FInventoryEntry>& GetEntries() const { return Entries; }

	// The HUD widget binds to this (the pawn forwards to it).
	UFUNCTION(BlueprintCallable, Category = "MVVM")
	UInventoryViewModel* GetInventoryViewModel() const { return InventoryVM; }

	// Fired after any successful mutation so observers (viewmodel) can refresh.
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

protected:
	// Rebuilds the viewmodel's item list from Entries. Bound to OnInventoryChanged (must be a
	// UFUNCTION for the dynamic delegate).
	UFUNCTION()
	void RebuildViewModel();

private:
	int32 IndexOfItem(const UItemDataAsset* Item) const;

	UPROPERTY()
	TArray<FInventoryEntry> Entries;

	UPROPERTY()
	TObjectPtr<UInventoryViewModel> InventoryVM;

	// Stable item-viewmodel identity, keyed by ItemId. Reusing the same VM across refreshes
	// lets Slate keep the matching ListView entry widget, and a count-only change updates one
	// row in place instead of rebuilding the list.
	UPROPERTY()
	TMap<FName, TObjectPtr<UItemViewModel>> ItemViewModelsById;
};
