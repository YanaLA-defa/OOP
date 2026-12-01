#pragma once

#include <string>

#include "ability_type.h"
#include "position.h"

class Game;
class Robot;

class IAbility {
public:
	virtual ~IAbility() = default;

	// Применяет способность. Возвращает false, если она не сработала.
	virtual bool Use(Game& game, Robot& user, Position target_position) = 0;
	virtual std::string GetName() const = 0;
	virtual AbilityType GetType() const = 0;
	virtual int GetEnergyCost() const = 0;
	// Максимальная дальность применения.
	virtual int GetRange() const = 0;
	virtual bool NeedsTarget() const = 0;
	virtual void Upgrade() = 0;
	virtual int GetLevel() const = 0;
};
