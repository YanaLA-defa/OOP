#pragma once

#include <vector>

#include "position.h"

class RobotFactory {
public:
	RobotFactory(Position top_left, int spawn_interval);

	Position GetTopLeft() const;
	int GetSpawnInterval() const;
	int GetTurnsSinceSpawn() const;
	std::vector<Position> GetOccupiedPositions() const;
	bool OccupiesPosition(Position position) const;
	// Вызывается в конце хода. Возвращает true, если пора создать врага.
	bool Tick();

private:
	Position top_left_;
	int spawn_interval_;
	int turns_since_spawn_;
};
