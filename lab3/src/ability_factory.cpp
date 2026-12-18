#include "ability_factory.h"

#include <stdexcept>

#include "heal_ability.h"
#include "melee_ability.h"
#include "ranged_ability.h"
#include "teleport_ability.h"

namespace {
const int kMaxAbilityLevel = 50;
}

std::shared_ptr<IAbility> AbilityFactory::Create(AbilityType type) const {
	switch (type) {
		case AbilityType::kMelee:
			return std::make_shared<MeleeAbility>();
		case AbilityType::kRanged:
			return std::make_shared<RangedAbility>();
		case AbilityType::kHeal:
			return std::make_shared<HealAbility>();
		case AbilityType::kTeleport:
			return std::make_shared<TeleportAbility>();
	}
	throw std::invalid_argument("Неизвестный тип способности");
}

std::shared_ptr<IAbility> AbilityFactory::Create(const AbilityData& data) const {
	if (data.level < 1 || data.level > kMaxAbilityLevel) {
		throw std::invalid_argument("Уровень способности вне допустимых пределов");
	}
	std::shared_ptr<IAbility> ability = Create(data.type);
	for (int level = 1; level < data.level; ++level) {
		ability->Upgrade();
	}
	return ability;
}

std::vector<AbilityType> AbilityFactory::GetAllTypes() const {
	return {AbilityType::kMelee, AbilityType::kRanged, AbilityType::kHeal,
			AbilityType::kTeleport};
}
