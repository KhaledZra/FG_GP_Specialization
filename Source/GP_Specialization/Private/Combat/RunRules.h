#pragma once

namespace DungeonRunRules
{
	struct Result
	{
		float Health = 0.f;
		int Cleared = 0;
		int CriticalHits = 0;
		int Gold = 0;
	};

	// CombatComponent supplies the random roll. The standalone test uses a fixed roll.
	float RollCriticalChance();

	inline float CalculateDamage(float Attack, float Defense)
	{
		float Damage = Attack - Defense;
		if (Damage < 1.f) return 1.f;

		return Damage;
	}

	inline Result Simulate(int Tier, float Health, float Attack, float Defense, float CriticalChance)
	{
		Result Run;
		Run.Health = Health;

		if (Tier < 1 || Tier > 3 || Health <= 0.f) return Run;

		if (CriticalChance < 0.f) CriticalChance = 0.f;
		if (CriticalChance > 1.f) CriticalChance = 1.f;

		for (int Room = 0; Room < 3; Room++)
		{
			float EnemyHealth = 20.f + 10.f * Tier + 5.f * Room;
			float EnemyAttack = 6.f + 4.f * Tier + Room;
			float EnemyDefense = 2.f * Tier;

			while (EnemyHealth > 0.f)
			{
				float Damage = CalculateDamage(Attack, EnemyDefense);

				if (RollCriticalChance() < CriticalChance)
				{
					Damage *= 2.f;
					Run.CriticalHits++;
				}

				EnemyHealth -= Damage;
				if (EnemyHealth <= 0.f) break;

				Run.Health -= CalculateDamage(EnemyAttack, Defense);
				if (Run.Health <= 0.f)
				{
					Run.Health = 0.f;
					return Run;
				}
			}

			Run.Cleared++;
		}

		Run.Gold = 10 * Tier;
		return Run;
	}
}
