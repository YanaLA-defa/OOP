#pragma once

#include "i_ability.h"

class GameWorld;
class Robot;

class ISelfAbility : public IAbility {
public:
	virtual bool Use(GameWorld& world, Robot& user) = 0;
};
