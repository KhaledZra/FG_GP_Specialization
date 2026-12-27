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