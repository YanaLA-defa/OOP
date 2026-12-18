#pragma once

#include "i_ability.h"
#include "position.h"

class GameWorld;
class Robot;

class ITargetedAbility : public IAbility {
public:
	virtual bool Use(GameWorld& world, Robot& user, Position target_position) = 0;
	virtual int GetRange() const = 0;
};
