#pragma once

#include "GP_Specialization/Public/FuzzyLogic/FuzzyLogicTypes.h"

class GP_SPECIALIZATION_API FFuzzyLogicCalculator
{
public:
	static FFuzzyResult Evaluate(const FFuzzyInput& Input);

private:
	static float CalculateUrgency(float CurrentValue);
	static float CalculateUsefulGain(float CurrentValue, float AdvertisedGain);

	static FFuzzyObjectScore ScoreObject(
		const FSmartObjectAdvertisement& Object,
		const FFuzzyInput& Input);
};
