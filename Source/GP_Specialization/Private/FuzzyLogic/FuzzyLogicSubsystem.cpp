#include "GP_Specialization/Public/FuzzyLogic/FuzzyLogicSubsystem.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GP_Specialization/Public/FuzzyLogic/FuzzyLogicCalculator.h"
#include "GP_Specialization/Public/Interfaces/SmartObjectTargetInterface.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectSubsystem.h"

FFuzzyResult UFuzzyLogicSubsystem::EvaluateNextObject(AActor* Adventurer)
{
	FFuzzyResult Failure;

	if (!IsValid(Adventurer) ||
		!Adventurer->Implements<USmartObjectTargetInterface>())
	{
		Failure.StatusMessage = TEXT("Invalid adventurer or missing target interface.");
		return Failure;
	}

	UWorld* World = GetWorld();
	USmartObjectSubsystem* SmartObjects = World
		? World->GetSubsystem<USmartObjectSubsystem>()
		: nullptr;

	if (!SmartObjects)
	{
		Failure.StatusMessage = TEXT("Smart Object Subsystem unavailable.");
		return Failure;
	}

	FFuzzyInput Input;

	// gets current advertisements and target's owned tags.
	SmartObjects->GetAllAdvertisements(Input.SmartObjects);
	ISmartObjectTargetInterface::Execute_GetOwnedTags(
		Adventurer, Input.OwnedTags);

	// Discover needs from the advertisements. Read each unique need once.
	for (const FSmartObjectAdvertisement& Object : Input.SmartObjects)
	{
		for (const FNeedEffectDelta& Effect : Object.AdvertisedDeltas)
		{
			if (!Input.NeedValues.Contains(Effect.TargetTag))
			{
				const float Value = ISmartObjectTargetInterface::Execute_GetTagValue(
					Adventurer, Effect.TargetTag);

				Input.NeedValues.Add(Effect.TargetTag, Value);
			}
		}
	}

	// Hand the Input to calculator and return its result.
	return FFuzzyLogicCalculator::Evaluate(Input);
}
