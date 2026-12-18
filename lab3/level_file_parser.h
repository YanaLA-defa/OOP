#pragma once

#include <sstream>
#include <string>
#include <vector>

#include "robot_spawner.h"
#include "status_factory.h"
#include "world_data.h"

class LevelFileParser {
public:
	WorldData Parse(const std::string& level_text, int enemy_rank_bonus) const;

private:
	void ReadDefinitions(const std::string& level_text, WorldData& world, int& enemy_rank,
						 std::vector<std::string>& map_rows) const;
	void ReadFactory(std::istringstream& words, WorldData& world) const;
	void CheckMapShape(const WorldData& world, const std::vector<std::string>& map_rows) const;
	void BuildMap(const std::vector<std::string>& map_rows, int enemy_rank, WorldData& world) const;
	CellData CreateCell(char symbol) const;
	void PlaceEntity(char symbol, Position position, int enemy_rank, WorldData& world) const;

	RobotSpawner robot_spawner_;
	StatusFactory status_factory_;
};
