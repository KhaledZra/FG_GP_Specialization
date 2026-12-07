#include "GP_Specialization/Public/core/DungeonGameplayTags.h"

namespace DungeonTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Need_Hunger, "Need.Hunger", "Adventurer satiety level");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Need_Energy, "Need.Energy", "Adventurer rest and stamina");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Need_Health, "Need.Health", "Adventurer physical vitality");
	
	// If we need more stuff just follow this pattern:
	// Also remember to edit the .h
	//UE_DEFINE_GAMEPLAY_TAG_COMMENT(Gear_Durability, "Gear.Durability", "Condition of equipped gear");
}