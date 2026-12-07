#pragma once

#include "NativeGameplayTags.h"

namespace DungeonTags
{
	GP_SPECIALIZATION_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Need_Hunger);
	GP_SPECIALIZATION_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Need_Energy);
	GP_SPECIALIZATION_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Need_Health);

	// If we need more stuff just follow this pattern:
	// Also remember to edit the .cpp
	//GP_SPECIALIZATION_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Gear_Durability);
}


