#include "robot_spawner.h"

#include <cstdlib>
#include <stdexcept>

namespace {
const RobotStats kPlayerStats = {100, 100, 20, 100, 100, 0, 50, 3, 4};
const RobotStats kAllyStats = {50, 50, 30, 50, 50, 0, 50, 2, 2};
const RobotStats kEnemyStats = {50, 50, 10, 50, 50, 0, 50, 2, 3};

}

RobotData RobotSpawner::CreateBaseData(bool is_enemy, const RobotStats& stats) const {
	RobotData data;
	data.state = RobotState{is_enemy, stats, 1, stats.speed, 0, Position(0, 0)};
	return data;
}

RobotData RobotSpawner::CreatePlayerData() const {
	return CreateBaseData(false, kPlayerStats);
}

RobotData RobotSpawner::CreateAllyData() const {
	RobotData data = CreateBaseData(false, kAllyStats);
	data.abilities.push_back(AbilityData{AbilityType::kHeal, 1});
	return data;
}

RobotData RobotSpawner::CreateEnemyData(int rank) const {
	if (rank < 1) {
		throw std::invalid_argument("Ранг врага должен быть не меньше 1");
	}
	RobotData data = CreateBaseData(true, kEnemyStats);
	bool gets_heal = std::rand() % 2 == 0;
	data.abilities.push_back(
		AbilityData{gets_heal ? AbilityType::kHeal : AbilityType::kTeleport, 1});
	Robot enemy = Restore(data);
	for (int current_rank = 1; current_rank < rank; ++current_rank) {
		enemy.RaiseRank();
	}
	return enemy.Describe();
}

Robot RobotSpawner::Restore(const RobotData& data) const {
	Robot robot(data.state);
	for (const AbilityData& ability : data.abilities) {
		robot.AddAbility(ability_factory_.Create(ability));
	}
	for (const StatusData& status : data.statuses) {
		robot.AddStatus(status_factory_.Create(status));
	}
	return robot;
}
