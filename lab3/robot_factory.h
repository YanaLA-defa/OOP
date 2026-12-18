#pragma once

#include <vector>

#include "factory_data.h"
#include "position.h"

class RobotFactory {
public:
	explicit RobotFactory(const FactoryData& data);

	std::vector<Position> GetOccupiedPositions() const;
	bool OccupiesPosition(Position position) const;
	bool Tick();

	FactoryData Describe() const;

private:
	Position top_left_;
	int spawn_interval_;
	int turns_since_spawn_;
};
