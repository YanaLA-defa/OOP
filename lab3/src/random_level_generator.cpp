#include "random_level_generator.h"

#include <algorithm>
#include <cstdlib>

#include "robot_factory.h"

namespace {
const int kFieldSize = 15;
const int kStartCoordinate = 1;
const int kPercentRange = 100;
const int kWallChancePercent = 10;
const int kHardTerrainChancePercent = 10;
const int kHardTerrainCost = 3;
const int kNormalCost = 1;
const int kBaseTwoStatusesPercent = 5;
const int kTwoStatusesGrowthPercent = 3;
const int kMaxTwoStatusesPercent = 30;
const int kBaseOneStatusPercent = 10;
const int kOneStatusGrowthPercent = 4;
const int kMaxOneStatusPercent = 40;
const int kAlliesCount = 2;
const int kBaseEnemiesCount = 3;
const int kMaxEnemiesCount = 8;
const int kFactoryOffsetFromCorner = 3;
const int kBaseFactoryInterval = 6;
const int kMinFactoryInterval = 2;
const int kMaxPlacementAttempts = 1000;
const int kRandomStatusKinds = 3;
}

WorldData RandomLevelGenerator::Generate(int level_index, const GameSettings& settings) const {
	WorldData world;
	world.width = kFieldSize;
	world.height = kFieldSize;
	for (int y = 0; y < world.height; ++y) {
		for (int x = 0; x < world.width; ++x) {
			world.cells.push_back(
				CreateRandomCell(Position(x, y), world.width, world.height, level_index));
		}
	}
	world.player_index = -1;
	world.player_start = Position(kStartCoordinate, kStartCoordinate);
	world.abilities_used_this_turn = 0;

	int enemy_rank = 1 + level_index + settings.enemy_rank_bonus;
	world.factory_enemy_rank = enemy_rank;
	world.factories.push_back(FactoryData{
		Position(world.width - kFactoryOffsetFromCorner, world.height - kFactoryOffsetFromCorner),
		std::max(kMinFactoryInterval, kBaseFactoryInterval - level_index), 0});

	int enemies_count = std::min(kMaxEnemiesCount, kBaseEnemiesCount + level_index);
	PlaceRobots(world, kAlliesCount, enemies_count, enemy_rank);
	return world;
}

CellData RandomLevelGenerator::CreateRandomCell(Position position, int width, int height,
												int level_index) const {
	CellData cell{true, kNormalCost, false, {}};
	bool is_border = position.GetX() == 0 || position.GetY() == 0 ||
					 position.GetX() == width - 1 || position.GetY() == height - 1;
	bool is_start = position.GetX() == kStartCoordinate && position.GetY() == kStartCoordinate;
	if (is_border || (!is_start && std::rand() % kPercentRange < kWallChancePercent)) {
		cell.is_passable = false;
		return cell;
	}
	if (!is_start && std::rand() % kPercentRange < kHardTerrainChancePercent) {
		cell.move_cost = kHardTerrainCost;
	}
	if (!is_start) {
		AddRandomStatuses(cell, level_index);
	}
	return cell;
}

void RandomLevelGenerator::AddRandomStatuses(CellData& cell, int level_index) const {
	int two_percent = std::min(kMaxTwoStatusesPercent,
							   kBaseTwoStatusesPercent + kTwoStatusesGrowthPercent * level_index);
	int one_percent = std::min(kMaxOneStatusPercent,
							   kBaseOneStatusPercent + kOneStatusGrowthPercent * level_index);
	int roll = std::rand() % kPercentRange;
	int statuses_count = 0;
	if (roll < two_percent) {
		statuses_count = 2;
	} else if (roll < two_percent + one_percent) {
		statuses_count = 1;
	}
	const StatusType kCellStatuses[kRandomStatusKinds] = {StatusType::kSlow, StatusType::kBurn,
														   StatusType::kOverload};
	for (int i = 0; i < statuses_count; ++i) {
		StatusType type = kCellStatuses[std::rand() % kRandomStatusKinds];
		cell.statuses.push_back(status_factory_.CreateDefaultData(type));
	}
}

bool RandomLevelGenerator::IsFreeForRobot(const WorldData& world, Position position) const {
	int index = position.GetY() * world.width + position.GetX();
	if (!world.cells[index].is_passable || position == world.player_start) {
		return false;
	}
	for (const FactoryData& factory : world.factories) {
		if (RobotFactory(factory).OccupiesPosition(position)) {
			return false;
		}
	}
	for (const RobotData& robot : world.robots) {
		if (robot.state.position == position) {
			return false;
		}
	}
	return true;
}

void RandomLevelGenerator::PlaceRobots(WorldData& world, int allies_count, int enemies_count,
									   int enemy_rank) const {
	for (int i = 0; i < allies_count + enemies_count; ++i) {
		bool is_enemy = i >= allies_count;
		for (int attempt = 0; attempt < kMaxPlacementAttempts; ++attempt) {
			Position position(std::rand() % world.width, std::rand() % world.height);
			if (!IsFreeForRobot(world, position)) {
				continue;
			}
			RobotData robot = is_enemy ? robot_spawner_.CreateEnemyData(enemy_rank)
									   : robot_spawner_.CreateAllyData();
			robot.state.position = position;
			world.robots.push_back(robot);
			break;
		}
	}
}
