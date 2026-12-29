#include "AiAdvisor.h"


void UAiAdvisor::EvaluateActions(FGameStateData GameData)
{
	for (auto action : Actions)
	{
		bool CanAfford = true;

		for (const auto& Cost : action.ResourceCosts)
		{
			if (Cost.ResourceType == EResourceType::Gold &&
				Cost.Amount > GameData.CurrentGold)
			{
				CanAfford = false;
				break;
			}

			if (Cost.ResourceType == EResourceType::Food &&
				Cost.Amount > GameData.CurrentFood)
			{
				CanAfford = false;
				break;
			}
		}

		if (CanAfford)
		{
			AvailableActions.Add(action);
		}
	}
	
	CalculateUtility(GameData);
}

void UAiAdvisor::CalculateUtility(FGameStateData GameData)
{
	// Calculate action utility here.
	for (auto action : AvailableActions)
	{
		for (auto& Action : AvailableActions)
		{
			float Cost = CalculateResourceCost(Action, GameData);

			Action.UtilityScore = Action.Benefit - Cost;
		}
	}
}

FGameAction UAiAdvisor::GetBestAction()
{
	FGameAction BestAction = AvailableActions[0];
	
	// Find the action with the highest utility.
	for (const auto& action : AvailableActions)
	{
		if (action.UtilityScore > BestAction.UtilityScore)
		{
			BestAction = action;
		}
	}
	
	return BestAction;
}

float UAiAdvisor::CalculateResourceCost(FGameAction Action, FGameStateData GameData)
{
	float TotalCost = 0;

	for (const auto& Cost : Action.ResourceCosts)
	{
		float AvailableAmount = 0;

		if (Cost.ResourceType == EResourceType::Gold)
		{
			AvailableAmount = GameData.CurrentGold;
		}
		else if (Cost.ResourceType == EResourceType::Food)
		{
			AvailableAmount = GameData.CurrentFood;
		}

		if (AvailableAmount <= 0)
		{
			return 9999.0f;
		}

		float RelativeCost = Cost.Amount / AvailableAmount;

		TotalCost += 50.0f * FMath::Square(RelativeCost);
	}

	return TotalCost;
}
