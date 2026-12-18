#include "level_file_parser.h"

#include <stdexcept>

namespace {
const int kNormalCost = 1;
const int kHardTerrainCost = 3;
const int kNoStart = -1;
}

WorldData LevelFileParser::Parse(const std::string& level_text, int enemy_rank_bonus) const {
	WorldData world;
	world.width = 0;
	world.height = 0;
	world.player_index = -1;
	world.player_start = Position(kNoStart, kNoStart);
	world.abilities_used_this_turn = 0;
	int enemy_rank = 1;
	std::vector<std::string> map_rows;

	ReadDefinitions(level_text, world, enemy_rank, map_rows);
	CheckMapShape(world, map_rows);
	world.factory_enemy_rank = enemy_rank + enemy_rank_bonus;
	BuildMap(map_rows, enemy_rank + enemy_rank_bonus, world);
	if (world.player_start.GetX() == kNoStart) {
		throw std::runtime_error("на карте нет старта игрока (P)");
	}
	return world;
}

void LevelFileParser::ReadDefinitions(const std::string& level_text, WorldData& world,
									  int& enemy_rank, std::vector<std::string>& map_rows) const {
	std::istringstream stream(level_text);
	std::string line;
	while (std::getline(stream, line)) {
		std::istringstream words(line);
		std::string keyword;
		if (!(words >> keyword)) {
			continue;
		}
		if (keyword == "size") {
			if (!(words >> world.width >> world.height)) {
				throw std::runtime_error("неверная строка size");
			}
		} else if (keyword == "enemy_rank") {
			if (!(words >> enemy_rank) || enemy_rank < 1) {
				throw std::runtime_error("неверная строка enemy_rank");
			}
		} else if (keyword == "factory") {
			ReadFactory(words, world);
		} else if (keyword == "map") {
			while (std::getline(stream, line) && line.rfind("endmap", 0) != 0) {
				map_rows.push_back(line);
			}
		} else {
			throw std::runtime_error("неизвестная строка: " + keyword);
		}
	}
}

void LevelFileParser::ReadFactory(std::istringstream& words, WorldData& world) const {
	int x = 0;
	int y = 0;
	int interval = 0;
	if (!(words >> x >> y >> interval) || interval < 1) {
		throw std::runtime_error("неверная строка factory");
	}
	world.factories.push_back(FactoryData{Position(x, y), interval, 0});
}

void LevelFileParser::CheckMapShape(const WorldData& world,
									const std::vector<std::string>& map_rows) const {
	if (world.width <= 0 || world.height <= 0 || map_rows.empty()) {
		throw std::runtime_error("не заданы size или map");
	}
	if (static_cast<int>(map_rows.size()) != world.height) {
		throw std::runtime_error("число строк карты не равно высоте поля");
	}
	for (std::string row : map_rows) {
		if (!row.empty() && row.back() == '\r') {
			row.pop_back();
		}
		if (static_cast<int>(row.size()) != world.width) {
			throw std::runtime_error("длина строки карты не равна ширине поля");
		}
	}
}

void LevelFileParser::BuildMap(const std::vector<std::string>& map_rows, int enemy_rank,
							   WorldData& world) const {
	for (int y = 0; y < world.height; ++y) {
		for (int x = 0; x < world.width; ++x) {
			char symbol = map_rows[y][x];
			world.cells.push_back(CreateCell(symbol));
			PlaceEntity(symbol, Position(x, y), enemy_rank, world);
		}
	}
}

CellData LevelFileParser::CreateCell(char symbol) const {
	CellData cell{true, kNormalCost, false, {}};
	switch (symbol) {
		case '#':
			cell.is_passable = false;
			break;
		case '~':
			cell.move_cost = kHardTerrainCost;
			break;
		case 's':
			cell.statuses.push_back(status_factory_.CreateDefaultData(StatusType::kSlow));
			break;
		case 'b':
			cell.statuses.push_back(status_factory_.CreateDefaultData(StatusType::kBurn));
			break;
		case 'o':
			cell.statuses.push_back(status_factory_.CreateDefaultData(StatusType::kOverload));
			break;
		case '.':
		case 'P':
		case 'E':
		case 'A':
			break;
		default:
			throw std::runtime_error(std::string("неизвестный символ карты: ") + symbol);
	}
	return cell;
}

void LevelFileParser::PlaceEntity(char symbol, Position position, int enemy_rank,
								  WorldData& world) const {
	if (symbol == 'P') {
		if (world.player_start.GetX() != kNoStart) {
			throw std::runtime_error("на карте больше одного старта игрока (P)");
		}
		world.player_start = position;
	} else if (symbol == 'E' || symbol == 'A') {
		RobotData robot = symbol == 'E' ? robot_spawner_.CreateEnemyData(enemy_rank)
										: robot_spawner_.CreateAllyData();
		robot.state.position = position;
		world.robots.push_back(robot);
	}
}
