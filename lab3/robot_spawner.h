#pragma once

#include "ability_factory.h"
#include "robot.h"
#include "robot_data.h"
#include "status_factory.h"

class RobotSpawner {
public:
	RobotData CreatePlayerData() const;
	RobotData CreateAllyData() const;
	RobotData CreateEnemyData(int rank) const;
	Robot Restore(const RobotData& data) const;

private:
	RobotData CreateBaseData(bool is_enemy, const RobotStats& stats) const;

	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
};
