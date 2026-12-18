#include "level_builder.h"

#include <utility>

WorldData LevelBuilder::AttachNewPlayer(WorldData level) const {
	return AttachPlayer(std::move(level), robot_spawner_.CreatePlayerData());
}

WorldData LevelBuilder::AttachExistingPlayer(WorldData level, const RobotData& previous_player,
											 const GameSettings& settings) const {
	RobotData player = previous_player;
	player.state.stats.energy = player.state.stats.max_energy;
	player.state.move_points = player.state.stats.speed;
	if (!settings.keep_statuses_between_levels) {
		player.statuses.clear();
	}
	return AttachPlayer(std::move(level), std::move(player));
}

WorldData LevelBuilder::AttachPlayer(WorldData level, RobotData player) const {
	player.state.position = level.player_start;
	level.robots.push_back(std::move(player));
	level.player_index = static_cast<int>(level.robots.size()) - 1;
	return level;
}
