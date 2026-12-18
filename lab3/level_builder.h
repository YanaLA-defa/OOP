#pragma once

#include "game_settings.h"
#include "robot_data.h"
#include "robot_spawner.h"
#include "world_data.h"

class LevelBuilder {
public:
	WorldData AttachNewPlayer(WorldData level) const;
	WorldData AttachExistingPlayer(WorldData level, const RobotData& previous_player,
								   const GameSettings& settings) const;

private:
	WorldData AttachPlayer(WorldData level, RobotData player) const;

	RobotSpawner robot_spawner_;
};
