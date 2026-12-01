#pragma once

#include "ability_factory.h"
#include "ability_type.h"
#include "robot.h"

// Создаёт готовых роботов игрока, союзников и врагов.
class RobotSpawner {
public:
	Robot CreatePlayer(AbilityType start_ability) const;
	Robot CreateAlly() const;
	Robot CreateEnemy() const;

private:
	AbilityFactory ability_factory_;
};
