// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ItemDataAsset.generated.h"

/**
 * Static, designer-authored data for one kind of item.
 * The "Model" side of an item; runtime quantity lives in the InventoryComponent.
 */
UCLASS(BlueprintType)
class GASMVVM58R_API UItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// Stable identity used to stack/match items in the inventory.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FName ItemId;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText Name;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UTexture2D> Icon;
};
