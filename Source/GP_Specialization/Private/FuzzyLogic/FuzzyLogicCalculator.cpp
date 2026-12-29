#include "GP_Specialization/Public/FuzzyLogic/FuzzyLogicCalculator.h"
#include "Engine/Engine.h"

float FFuzzyLogicCalculator::CalculateUrgency(float CurrentValue)
{
	return FMath::Square(1.0f - CurrentValue / 100.0f);
}

float FFuzzyLogicCalculator::CalculateUsefulGain(
	float CurrentValue, float AdvertisedGain)
{
	return FMath::Min(AdvertisedGain, 100.0f - CurrentValue);
}

FFuzzyObjectScore FFuzzyLogicCalculator::ScoreObject(
	const FSmartObjectAdvertisement& Object,
	const FFuzzyInput& Input)
{
	FFuzzyObjectScore ObjectScore;
	ObjectScore.Advertisement = Object;

	if (Object.bIsClaimed)
	{
		ObjectScore.ExclusionReason = TEXT("Object is already claimed.");
		return ObjectScore;
	}

	if (!Input.OwnedTags.HasAll(Object.RequiredTargetTags))
	{
		ObjectScore.ExclusionReason = TEXT("Missing required target tags.");
		return ObjectScore;
	}

	for (const FNeedEffectDelta& Effect : Object.AdvertisedDeltas)
	{
		const float* NeedValue = Input.NeedValues.Find(Effect.TargetTag);

		// Handles negative or missing values
		if (!NeedValue || Effect.Magnitude < 0.0f)
		{
			ObjectScore.ExclusionReason = !NeedValue
				? TEXT("Missing need value in input.")
				: TEXT("Negative need effects are not supported.");
			ObjectScore.NeedScores.Reset();
			ObjectScore.TotalScore = 0.0f;
			return ObjectScore;
		}

		FFuzzyNeedScore NeedScore;
		NeedScore.NeedTag = Effect.TargetTag;
		NeedScore.CurrentValue = FMath::Clamp(*NeedValue, 0.0f, 100.0f);
		NeedScore.AdvertisedGain = Effect.Magnitude;
		NeedScore.Urgency = CalculateUrgency(NeedScore.CurrentValue);
		NeedScore.UsefulGain = CalculateUsefulGain(
			NeedScore.CurrentValue, NeedScore.AdvertisedGain);
		NeedScore.Contribution = NeedScore.Urgency * NeedScore.UsefulGain;

		ObjectScore.TotalScore += NeedScore.Contribution;
		ObjectScore.NeedScores.Add(NeedScore);
	}

	ObjectScore.bIsEligible = true;
	return ObjectScore;
}

FFuzzyResult FFuzzyLogicCalculator::Evaluate(const FFuzzyInput& Input)
{
	FFuzzyResult Result;
	float HighestScore = 0.0f;

	// loop through all objects and log their score
	for (const FSmartObjectAdvertisement& Object : Input.SmartObjects)
	{
		FFuzzyObjectScore Score = ScoreObject(Object, Input);

		if (Score.bIsEligible)
		{
			HighestScore = FMath::Max(HighestScore, Score.TotalScore);
		}

		Result.AllObjectScores.Add(Score);
	}

	if (HighestScore <= 0.0f)
	{
		Result.StatusMessage = Input.SmartObjects.IsEmpty()
			? TEXT("No smart objects available.")
			: TEXT("No eligible object has a positive score.");
		return Result;
	}

	// handles tied scores
	constexpr float TieTolerance = 0.0001f;
	TArray<int32> TiedIndices;

	for (int32 Index = 0; Index < Result.AllObjectScores.Num(); ++Index)
	{
		const FFuzzyObjectScore& Score = Result.AllObjectScores[Index];

		if (Score.bIsEligible && Score.TotalScore > 0.0f &&
			FMath::IsNearlyEqual(Score.TotalScore, HighestScore, TieTolerance))
		{
			TiedIndices.Add(Index);
		}
	}

	const int32 SelectedIndex = TiedIndices.Num() == 1
		? TiedIndices[0]
		: TiedIndices[FMath::RandRange(0, TiedIndices.Num() - 1)];

	const FFuzzyObjectScore& Selected = Result.AllObjectScores[SelectedIndex];

	Result.bHasSelection = true;
	Result.SelectedObject = Selected.Advertisement;
	Result.SelectedScore = Selected.TotalScore;
	Result.StatusMessage = TiedIndices.Num() > 1
		? TEXT("Randomly selected among tied highest scores.")
		: TEXT("Selected the highest-scoring eligible object.");
	
	
	// Debug stuffs
	for (const FFuzzyObjectScore& Score : Result.AllObjectScores)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s | Eligible: %d | Score: %.2f | Reason: %s"),
			*Score.Advertisement.DisplayName.ToString(),
			Score.bIsEligible,
			Score.TotalScore,
			*Score.ExclusionReason);
	}
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(10, 5.f, FColor::Green, FString::Printf(TEXT("Picked: %s (%.2f)"), *Result.SelectedObject.DisplayName.ToString(), Result.SelectedScore));

		for (int32 i = 0; i < Result.AllObjectScores.Num(); ++i)
		{
			const FFuzzyObjectScore& S = Result.AllObjectScores[i];
			GEngine->AddOnScreenDebugMessage(11 + i, 5.f, FColor::Yellow, FString::Printf(TEXT("%s: %.2f %s"), *S.Advertisement.DisplayName.ToString(), S.TotalScore, *S.ExclusionReason));
		}
	}

	return Result;
}

