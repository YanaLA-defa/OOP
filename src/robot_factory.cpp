#include "robot_factory.h"

#include <stdexcept>

namespace {
const int kSize = 2;
}

RobotFactory::RobotFactory(Position top_left, int spawn_interval)
	: top_left_(top_left), spawn_interval_(spawn_interval), turns_since_spawn_(0) {
	if (spawn_interval < 1) {
		throw std::invalid_argument("Spawn interval must be at least 1");
	}
}

Position RobotFactory::GetTopLeft() const { return top_left_; }
int RobotFactory::GetSpawnInterval() const { return spawn_interval_; }
int RobotFactory::GetTurnsSinceSpawn() const { return turns_since_spawn_; }

std::vector<Position> RobotFactory::GetOccupiedPositions() const {
	std::vector<Position> positions;
	for (int y = 0; y < kSize; ++y) {
		for (int x = 0; x < kSize; ++x) {
			positions.push_back(top_left_.Shifted(x, y));
		}
	}
	return positions;
}

bool RobotFactory::OccupiesPosition(Position position) const {
	int offset_x = position.GetX() - top_left_.GetX();
	int offset_y = position.GetY() - top_left_.GetY();
	return offset_x >= 0 && offset_x < kSize && offset_y >= 0 && offset_y < kSize;
}

bool RobotFactory::Tick() {
	++turns_since_spawn_;
	if (turns_since_spawn_ >= spawn_interval_) {
		turns_since_spawn_ = 0;
		return true;
	}
	return false;
}
