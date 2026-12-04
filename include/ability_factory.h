#pragma once

#include <memory>
#include <vector>

#include "ability_type.h"
#include "i_ability.h"

class AbilityFactory {
public:
	std::unique_ptr<IAbility> Create(AbilityType type) const;
	std::vector<AbilityType> GetAllTypes() const;
};
