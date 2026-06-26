// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class GASMVVM58R : ModuleRules
{
	public GASMVVM58R(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
            "Core", 
            "CoreUObject", 
            "Engine", 
            "InputCore", 

            // Added
            "UMG",
            "Slate",
            "SlateCore",            // FSlateColor (returned from a UFUNCTION conversion) lives here
            "GameplayAbilities",
            "GameplayTags",
            "GameplayTasks",        // UAbilitySystemComponent's base (UGameplayTasksComponent) — needed once we subclass the ASC
            "ModelViewViewModel",   // UMVVMViewModelBase (pulls in FieldNotification transitively)
        });

		PrivateDependencyModuleNames.AddRange(new string[] {  });

        PublicIncludePaths.AddRange(new string[] {
            ModuleDirectory
        });

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
