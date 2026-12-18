#pragma once

#include <memory>
#include <vector>

#include "ability_data.h"
#include "ability_type.h"
#include "i_ability.h"

class AbilityFactory {
public:
	std::shared_ptr<IAbility> Create(AbilityType type) const;
	std::shared_ptr<IAbility> Create(const AbilityData& data) const;
	std::vector<AbilityType> GetAllTypes() const;
};
