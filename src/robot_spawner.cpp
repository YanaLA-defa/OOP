#include "robot_spawner.h"

#include <cstdlib>

namespace {
// Порядок: здоровье, макс. здоровье, атака, энергия, макс. энергия,
//          опыт, опыт до ранга, скорость, дальность видимости.
const RobotStats kPlayerStats = {100, 100, 20, 100, 100, 0, 50, 3, 4};
const RobotStats kAllyStats = {50, 50, 30, 50, 50, 0, 50, 2, 2};
const RobotStats kEnemyStats = {50, 50, 10, 50, 50, 0, 50, 2, 3};
}

Robot RobotSpawner::CreatePlayer(AbilityType start_ability) const {
	Robot player(false, kPlayerStats);
	player.AddAbility(ability_factory_.Create(start_ability));
	return player;
}

Robot RobotSpawner::CreateAlly() const {
	Robot ally(false, kAllyStats);
	ally.AddAbility(ability_factory_.Create(AbilityType::kHeal));
	return ally;
}

// Враг получает случайную способность: Лечение или Телепортация.
Robot RobotSpawner::CreateEnemy() const {
	Robot enemy(true, kEnemyStats);
	bool gets_heal = std::rand() % 2 == 0;
	enemy.AddAbility(ability_factory_.Create(gets_heal ? AbilityType::kHeal
													   : AbilityType::kTeleport));
	return enemy;
}
