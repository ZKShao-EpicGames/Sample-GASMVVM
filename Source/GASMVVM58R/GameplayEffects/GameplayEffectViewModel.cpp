// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayEffects/GameplayEffectViewModel.h"
#include "Engine/World.h" // UWorld::GetTimeSeconds

void UGameplayEffectViewModel::SetIcon(UTexture2D* NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Icon, NewValue);
}

void UGameplayEffectViewModel::SetName(FText NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Name, NewValue);
}

void UGameplayEffectViewModel::SetDescription(FText NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(Description, NewValue);
}

void UGameplayEffectViewModel::SetStackCount(int32 NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(StackCount, NewValue);
}

void UGameplayEffectViewModel::SetPositiveType(EGameplayEffectPositiveType NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(PositiveType, NewValue);
}

void UGameplayEffectViewModel::InitDuration(float InDuration, float InStartWorldTime)
{
	UE_MVVM_SET_PROPERTY_VALUE(Duration, InDuration);
	UE_MVVM_SET_PROPERTY_VALUE(StartWorldTime, InStartWorldTime);
}

float UGameplayEffectViewModel::GetRemainingDurationPercentage() const
{
	// Infinite effects are conceptually "always full"; instant effects have no duration.
	if (Duration < 0.f)
	{
		return 1.0f;
	}

	// Finite: remaining / total, against the same world clock GAS stamped StartWorldTime in.
	;
	if (const UWorld* World = GetWorld())
	{
		const float Remaining = (StartWorldTime + Duration) - World->GetTimeSeconds();
		return FMath::Clamp(Remaining / Duration, 0.0f, 1.0f);
	}

	return 1.0f;
}
