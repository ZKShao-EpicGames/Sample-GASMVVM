// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "HealthViewModel.generated.h"

/**
 * Pure presentation model for pawn vitals. Knows nothing about GAS — the pawn (which owns it)
 * watches the health attributes and pushes values in via the setters; the HUD binds to the
 * FieldNotify fields.
 */
UCLASS(BlueprintType)
class GASMVVM58R_API UHealthViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	float GetHealth() const { return Health; }
	void SetHealth(float NewValue);

	float GetMaxHealth() const { return MaxHealth; }
	void SetMaxHealth(float NewValue);

	// Derived field: bind a ProgressBar.Percent to this directly.
	UFUNCTION(BlueprintPure, FieldNotify, Category = "PawnState")
	float GetHealthPercent() const;

	// Derived field: "Health / MaxHealth" for a single TextBlock, no UMG-side formatting.
	UFUNCTION(BlueprintPure, FieldNotify, Category = "PawnState")
	FText GetHealthText() const;

private:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "PawnState", meta = (AllowPrivateAccess = "true"))
	float Health = 0.f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Getter, Setter, Category = "PawnState", meta = (AllowPrivateAccess = "true"))
	float MaxHealth = 0.f;
};
