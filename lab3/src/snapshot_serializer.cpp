#include "snapshot_serializer.h"

#include <sstream>
#include <vector>

#include "save_load_error.h"

namespace {
const char* const kHeader = "ROBOTS_SAVE";
const int kFormatVersion = 1;
const int kMaxCoordinate = 1000;
const int kMaxValue = 1000000;
const int kMaxCellsCount = 900;
const int kMaxRobotsCount = 1000;
const int kMaxFactoriesCount = 100;
const int kMaxAbilitiesCount = 4;
const int kMaxStatusesCount = 16;
const int kMaxLevelIndex = 1000;
const int kMaxRank = 2000;
const int kLastModeValue = 2;
const int kLastDifficultyValue = 2;
const int kLastStatusTypeValue = 3;
const int kLastAbilityTypeValue = 3;
}

std::string SnapshotSerializer::ToText(const GameSnapshot& snapshot) const {
	std::ostringstream out;
	const GameSettings& settings = snapshot.settings;
	const WorldData& world = snapshot.world;
	out << kHeader << " " << kFormatVersion << "\n";
	out << "mode " << static_cast<int>(snapshot.mode) << "\n";
	out << "settings " << static_cast<int>(settings.difficulty) << " " << settings.enemy_rank_bonus
		<< " " << settings.single_ability_use_per_turn << " " << settings.random_status_each_turn
		<< " " << settings.keep_statuses_between_levels << " " << settings.forbid_ability_upgrades
		<< "\n";
	out << "level " << snapshot.level_index << "\n";
	out << "world " << world.width << " " << world.height << " " << world.player_index << " "
		<< world.player_start.GetX() << " " << world.player_start.GetY() << " "
		<< world.factory_enemy_rank << " " << world.abilities_used_this_turn << "\n";
	out << "cells " << world.cells.size() << "\n";
	for (const CellData& cell : world.cells) {
		out << WriteCell(cell) << "\n";
	}
	out << "robots " << world.robots.size() << "\n";
	for (const RobotData& robot : world.robots) {
		out << WriteRobot(robot) << "\n";
	}
	out << "factories " << world.factories.size() << "\n";
	for (const FactoryData& factory : world.factories) {
		out << WriteFactory(factory) << "\n";
	}
	out << "END\n";
	return out.str();
}

std::string SnapshotSerializer::WriteStatus(const StatusData& status) const {
	return std::to_string(static_cast<int>(status.type)) + " " +
		   std::to_string(status.first_value) + " " + std::to_string(status.second_value);
}

std::string SnapshotSerializer::WriteCell(const CellData& cell) const {
	std::string line = std::string(cell.is_passable ? "1" : "0") + " " +
					   std::to_string(cell.move_cost) + " " + (cell.is_discovered ? "1" : "0") +
					   " " + std::to_string(cell.statuses.size());
	for (const StatusData& status : cell.statuses) {
		line += " " + WriteStatus(status);
	}
	return line;
}

std::string SnapshotSerializer::WriteRobot(const RobotData& robot) const {
	const RobotState& state = robot.state;
	const RobotStats& stats = state.stats;
	std::vector<int> numbers = {state.is_enemy ? 1 : 0, state.rank, state.move_points,
								state.pending_level_ups, state.position.GetX(),
								state.position.GetY(), stats.health, stats.max_health,
								stats.attack, stats.energy, stats.max_energy, stats.exp,
								stats.exp_to_level, stats.speed, stats.sight_range,
								static_cast<int>(robot.abilities.size())};
	for (const AbilityData& ability : robot.abilities) {
		numbers.push_back(static_cast<int>(ability.type));
		numbers.push_back(ability.level);
	}
	numbers.push_back(static_cast<int>(robot.statuses.size()));
	std::string line = "robot";
	for (int number : numbers) {
		line += " " + std::to_string(number);
	}
	for (const StatusData& status : robot.statuses) {
		line += " " + WriteStatus(status);
	}
	return line;
}

std::string SnapshotSerializer::WriteFactory(const FactoryData& factory) const {
	return "factory " + std::to_string(factory.top_left.GetX()) + " " +
		   std::to_string(factory.top_left.GetY()) + " " + std::to_string(factory.spawn_interval) +
		   " " + std::to_string(factory.turns_since_spawn);
}

GameSnapshot SnapshotSerializer::FromText(const std::string& text) const {
	TokenReader reader(text);
	reader.Expect(kHeader);
	if (reader.ReadInt(0, kMaxValue, "версия формата") != kFormatVersion) {
		throw SaveLoadError(SaveFailure::kInvalidData, "неподдерживаемая версия файла");
	}
	GameSnapshot snapshot;
	reader.Expect("mode");
	snapshot.mode = static_cast<GameModeId>(reader.ReadInt(0, kLastModeValue, "режим игры"));
	snapshot.settings = ReadSettings(reader);
	reader.Expect("level");
	snapshot.level_index = reader.ReadInt(0, kMaxLevelIndex, "номер уровня");
	snapshot.world = ReadWorld(reader);
	reader.Expect("END");
	if (!reader.IsFinished()) {
		throw SaveLoadError(SaveFailure::kInvalidData, "лишние данные после END");
	}
	return snapshot;
}

WorldData SnapshotSerializer::ReadWorld(TokenReader& reader) const {
	WorldData world;
	reader.Expect("world");
	world.width = reader.ReadInt(0, kMaxCoordinate, "ширина поля");
	world.height = reader.ReadInt(0, kMaxCoordinate, "высота поля");
	world.player_index = reader.ReadInt(-1, kMaxRobotsCount, "индекс игрока");
	int start_x = reader.ReadInt(-kMaxCoordinate, kMaxCoordinate, "старт игрока по x");
	int start_y = reader.ReadInt(-kMaxCoordinate, kMaxCoordinate, "старт игрока по y");
	world.player_start = Position(start_x, start_y);
	world.factory_enemy_rank = reader.ReadInt(0, kMaxRank, "ранг врагов завода");
	world.abilities_used_this_turn = reader.ReadInt(0, kMaxValue, "применения способностей");

	reader.Expect("cells");
	int cells_count = reader.ReadInt(0, kMaxCellsCount, "число клеток");
	for (int i = 0; i < cells_count; ++i) {
		world.cells.push_back(ReadCell(reader));
	}
	reader.Expect("robots");
	int robots_count = reader.ReadInt(0, kMaxRobotsCount, "число роботов");
	for (int i = 0; i < robots_count; ++i) {
		world.robots.push_back(ReadRobot(reader));
	}
	reader.Expect("factories");
	int factories_count = reader.ReadInt(0, kMaxFactoriesCount, "число заводов");
	for (int i = 0; i < factories_count; ++i) {
		world.factories.push_back(ReadFactory(reader));
	}
	return world;
}

GameSettings SnapshotSerializer::ReadSettings(TokenReader& reader) const {
	reader.Expect("settings");
	GameSettings settings;
	settings.difficulty =
		static_cast<Difficulty>(reader.ReadInt(0, kLastDifficultyValue, "сложность"));
	settings.enemy_rank_bonus = reader.ReadInt(0, kMaxRank, "бонус ранга врагов");
	settings.single_ability_use_per_turn = reader.ReadFlag("модификатор 1");
	settings.random_status_each_turn = reader.ReadFlag("модификатор 2");
	settings.keep_statuses_between_levels = reader.ReadFlag("модификатор 3");
	settings.forbid_ability_upgrades = reader.ReadFlag("модификатор 4");
	return settings;
}

StatusData SnapshotSerializer::ReadStatus(TokenReader& reader) const {
	StatusData status;
	status.type = static_cast<StatusType>(reader.ReadInt(0, kLastStatusTypeValue, "тип статуса"));
	status.first_value = reader.ReadInt(0, kMaxValue, "значение статуса");
	status.second_value = reader.ReadInt(0, kMaxValue, "значение статуса");
	return status;
}

CellData SnapshotSerializer::ReadCell(TokenReader& reader) const {
	CellData cell;
	cell.is_passable = reader.ReadFlag("проходимость клетки");
	cell.move_cost = reader.ReadInt(1, kMaxValue, "стоимость клетки");
	cell.is_discovered = reader.ReadFlag("признак открытия клетки");
	int statuses_count = reader.ReadInt(0, kMaxStatusesCount, "число статусов клетки");
	for (int i = 0; i < statuses_count; ++i) {
		cell.statuses.push_back(ReadStatus(reader));
	}
	return cell;
}

RobotData SnapshotSerializer::ReadRobot(TokenReader& reader) const {
	reader.Expect("robot");
	RobotData robot;
	RobotState& state = robot.state;
	state.is_enemy = reader.ReadFlag("признак врага");
	state.rank = reader.ReadInt(1, kMaxRank, "ранг");
	state.move_points = reader.ReadInt(0, kMaxValue, "очки движения");
	state.pending_level_ups = reader.ReadInt(0, kMaxRank, "ожидающие повышения");
	int x = reader.ReadInt(-kMaxCoordinate, kMaxCoordinate, "позиция робота по x");
	int y = reader.ReadInt(-kMaxCoordinate, kMaxCoordinate, "позиция робота по y");
	state.position = Position(x, y);
	RobotStats& stats = state.stats;
	stats.health = reader.ReadInt(0, kMaxValue, "здоровье");
	stats.max_health = reader.ReadInt(0, kMaxValue, "максимальное здоровье");
	stats.attack = reader.ReadInt(0, kMaxValue, "атака");
	stats.energy = reader.ReadInt(0, kMaxValue, "энергия");
	stats.max_energy = reader.ReadInt(0, kMaxValue, "максимальная энергия");
	stats.exp = reader.ReadInt(0, kMaxValue, "опыт");
	stats.exp_to_level = reader.ReadInt(0, kMaxValue, "опыт до ранга");
	stats.speed = reader.ReadInt(0, kMaxValue, "скорость");
	stats.sight_range = reader.ReadInt(0, kMaxValue, "дальность обзора");
	int abilities_count = reader.ReadInt(0, kMaxAbilitiesCount, "число способностей");
	for (int i = 0; i < abilities_count; ++i) {
		AbilityData ability;
		ability.type = static_cast<AbilityType>(
			reader.ReadInt(0, kLastAbilityTypeValue, "тип способности"));
		ability.level = reader.ReadInt(1, kMaxValue, "уровень способности");
		robot.abilities.push_back(ability);
	}
	int statuses_count = reader.ReadInt(0, kMaxStatusesCount, "число статусов робота");
	for (int i = 0; i < statuses_count; ++i) {
		robot.statuses.push_back(ReadStatus(reader));
	}
	return robot;
}

FactoryData SnapshotSerializer::ReadFactory(TokenReader& reader) const {
	reader.Expect("factory");
	int x = reader.ReadInt(-kMaxCoordinate, kMaxCoordinate, "позиция завода по x");
	int y = reader.ReadInt(-kMaxCoordinate, kMaxCoordinate, "позиция завода по y");
	int interval = reader.ReadInt(0, kMaxValue, "интервал завода");
	int turns = reader.ReadInt(0, kMaxValue, "ходы завода");
	return FactoryData{Position(x, y), interval, turns};
}
