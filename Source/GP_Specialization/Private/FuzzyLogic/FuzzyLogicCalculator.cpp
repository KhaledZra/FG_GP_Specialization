#include "GP_Specialization/Public/FuzzyLogic/FuzzyLogicCalculator.h"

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
