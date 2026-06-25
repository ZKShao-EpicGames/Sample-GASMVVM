// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectPositiveType.generated.h"

/**
 * Whether an effect reads as good, bad, or neutral for the player (drives HUD tint/sorting).
 * Kept GAS-free so both the GAS UI-data component and the GAS-agnostic viewmodel can use it.
 */
UENUM(BlueprintType)
enum class EGameplayEffectPositiveType : uint8
{
	Neutral,
	Positive,
	Negative
};
