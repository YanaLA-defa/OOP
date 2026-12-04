#include "ability_factory.h"

#include <stdexcept>

#include "heal_ability.h"
#include "melee_ability.h"
#include "ranged_ability.h"
#include "teleport_ability.h"

std::unique_ptr<IAbility> AbilityFactory::Create(AbilityType type) const {
	switch (type) {
		case AbilityType::kMelee:
			return std::make_unique<MeleeAbility>();
		case AbilityType::kRanged:
			return std::make_unique<RangedAbility>();
		case AbilityType::kHeal:
			return std::make_unique<HealAbility>();
		case AbilityType::kTeleport:
			return std::make_unique<TeleportAbility>();
	}
	throw std::invalid_argument("Unknown ability type");
}

std::vector<AbilityType> AbilityFactory::GetAllTypes() const {
	return {AbilityType::kMelee, AbilityType::kRanged, AbilityType::kHeal,
			AbilityType::kTeleport};
}
