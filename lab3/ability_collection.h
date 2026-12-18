#pragma once

#include <memory>
#include <vector>

#include "ability_data.h"
#include "ability_type.h"
#include "i_ability.h"
#include "i_self_ability.h"
#include "i_targeted_ability.h"

class AbilityCollection {
public:
	void Add(std::shared_ptr<IAbility> ability);
	bool Has(AbilityType type) const;
	int GetCount() const;
	bool IsValidSlot(int slot) const;
	const IAbility& Get(int slot) const;
	void Upgrade(int slot);

	ISelfAbility* FindSelf(int slot) const;
	ITargetedAbility* FindTargeted(int slot) const;

	std::vector<AbilityData> Describe() const;

private:
	std::vector<std::shared_ptr<IAbility>> abilities_;
};
