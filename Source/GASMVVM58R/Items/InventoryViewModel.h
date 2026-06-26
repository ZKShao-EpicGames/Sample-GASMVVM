// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "InventoryViewModel.generated.h"

class UItemViewModel;

/**
 * Pure presentation model for the inventory: just the list of item viewmodels the
 * HUD ListView binds to. Knows nothing about the inventory component or its data;
 * the InventoryComponent (which owns it) builds the item viewmodels and pushes them in.
 */
UCLASS(BlueprintType)
class GASMVVM58R_API UInventoryViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	TArray<TObjectPtr<UItemViewModel>> GetItems() const { return Items; }
	void SetItems(const TArray<TObjectPtr<UItemViewModel>>& NewValue);

private:
	// Bound to the HUD ListView's item source.
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Inventory", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<UItemViewModel>> Items;
};
