#pragma once

#include <string>

#include "cell_data.h"
#include "factory_data.h"
#include "game_settings.h"
#include "game_snapshot.h"
#include "robot_data.h"
#include "status_data.h"
#include "token_reader.h"

class SnapshotSerializer {
public:
	std::string ToText(const GameSnapshot& snapshot) const;
	GameSnapshot FromText(const std::string& text) const;

private:
	std::string WriteStatus(const StatusData& status) const;
	std::string WriteCell(const CellData& cell) const;
	std::string WriteRobot(const RobotData& robot) const;
	std::string WriteFactory(const FactoryData& factory) const;

	GameSettings ReadSettings(TokenReader& reader) const;
	WorldData ReadWorld(TokenReader& reader) const;
	StatusData ReadStatus(TokenReader& reader) const;
	CellData ReadCell(TokenReader& reader) const;
	RobotData ReadRobot(TokenReader& reader) const;
	FactoryData ReadFactory(TokenReader& reader) const;
};
