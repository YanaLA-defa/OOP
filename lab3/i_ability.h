#pragma once

#include <string>

#include "ability_type.h"

class IAbility {
public:
	virtual ~IAbility() = default;

	virtual std::string GetName() const = 0;
	virtual AbilityType GetType() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual void Upgrade() = 0;
	virtual int GetLevel() const = 0;
};
