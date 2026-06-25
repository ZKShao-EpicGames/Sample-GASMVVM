// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "ItemViewModel.generated.h"

class UTexture2D;

// Pure presentation model for a single inventory row. One of these is created per
// stack and handed to a WBP_ItemEntry via the ListView. Unaware of the item data
// asset or inventory component — the owner populates it through the setters.
UCLASS(BlueprintType)
class GASMVVM58R_API UItemViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UTexture2D* GetIcon() const { return Icon; }
	void SetIcon(UTexture2D* NewValue);

	FText GetName() const { return Name; }
	void SetName(FText NewValue);

	FText GetDescription() const { return Description; }
	void SetDescription(FText NewValue);

	int32 GetCount() const { return Count; }
	void SetCount(int32 NewValue);

private:
	// Item icon, should be squares
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Item", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTexture2D> Icon;

	// Item name to display
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Item", meta = (AllowPrivateAccess = "true"))
	FText Name;

	// Item description to display
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Item", meta = (AllowPrivateAccess = "true"))
	FText Description;

	// How many are held in this stack
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "Item", meta = (AllowPrivateAccess = "true"))
	int32 Count = 0;
};
