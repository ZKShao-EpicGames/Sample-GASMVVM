// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

class UItemDataAsset;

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
	// Add Count of Item; stacks onto an existing entry with the same ItemId.
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddItem(UItemDataAsset* Item, int32 Count = 1);

	// Remove up to Count of Item; drops the stack when it hits zero.
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void RemoveItem(UItemDataAsset* Item, int32 Count = 1);

	const TArray<FInventoryEntry>& GetEntries() const { return Entries; }

	// Fired after any successful mutation so observers (viewmodel) can refresh.
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

private:
	int32 IndexOfItem(const UItemDataAsset* Item) const;

	UPROPERTY()
	TArray<FInventoryEntry> Entries;
};
