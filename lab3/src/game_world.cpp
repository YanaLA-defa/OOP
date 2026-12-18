#include "game_world.h"

#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace {
const int kInteractionMoveCost = 1;
const int kDirectionsCount = 4;
const int kDirectionX[kDirectionsCount] = {0, 0, -1, 1};
const int kDirectionY[kDirectionsCount] = {-1, 1, 0, 0};
}

GameWorld::GameWorld(const WorldData& data, const GameSettings& settings)
	: field_(data.width, data.height, data.cells),
	  settings_(settings),
	  player_index_(data.player_index),
	  player_start_(data.player_start),
	  factory_enemy_rank_(data.factory_enemy_rank),
	  abilities_used_this_turn_(data.abilities_used_this_turn) {
	for (const RobotData& robot : data.robots) {
		robots_.push_back(robot_spawner_.Restore(robot));
	}
	for (const FactoryData& factory : data.factories) {
		factories_.push_back(RobotFactory(factory));
	}
	Validate();
	UpdateVisibility();
}

void GameWorld::Validate() const {
	if (player_index_ < 0 || player_index_ >= GetRobotsCount() ||
		robots_[player_index_].IsEnemy() || !robots_[player_index_].IsAlive()) {
		throw std::invalid_argument("В мире должен быть ровно один живой робот игрока");
	}
	if (factory_enemy_rank_ < 1 || abilities_used_this_turn_ < 0) {
		throw std::invalid_argument("Некорректные параметры мира");
	}
	if (!field_.IsPassable(player_start_)) {
		throw std::invalid_argument("Старт игрока должен быть на проходимой клетке");
	}
	for (const RobotFactory& factory : factories_) {
		for (const Position& position : factory.GetOccupiedPositions()) {
			if (!field_.IsValidPosition(position)) {
				throw std::invalid_argument("Завод должен целиком находиться на поле");
			}
		}
	}
	for (int i = 0; i < GetRobotsCount(); ++i) {
		if (!robots_[i].IsAlive()) {
			continue;
		}
		Position position = robots_[i].GetPosition();
		if (!field_.IsPassable(position) || IsFactoryAt(position)) {
			throw std::invalid_argument("Робот стоит на непроходимой клетке или на заводе");
		}
		if (GetRobotIndexAt(position) != i) {
			throw std::invalid_argument("Два робота стоят на одной клетке");
		}
	}
}

WorldData GameWorld::Describe() const {
	WorldData data;
	data.width = field_.GetWidth();
	data.height = field_.GetHeight();
	data.cells = field_.Describe();
	data.player_index = -1;
	for (int i = 0; i < GetRobotsCount(); ++i) {
		if (!robots_[i].IsAlive()) {
			continue;
		}
		if (i == player_index_) {
			data.player_index = static_cast<int>(data.robots.size());
		}
		data.robots.push_back(robots_[i].Describe());
	}
	for (const RobotFactory& factory : factories_) {
		data.factories.push_back(factory.Describe());
	}
	data.player_start = player_start_;
	data.factory_enemy_rank = factory_enemy_rank_;
	data.abilities_used_this_turn = abilities_used_this_turn_;
	return data;
}

int GameWorld::GetPlayerIndex() const { return player_index_; }
int GameWorld::GetRobotsCount() const { return static_cast<int>(robots_.size()); }
const Robot& GameWorld::GetRobot(int index) const { return robots_.at(index); }
Robot& GameWorld::GetRobotRef(int index) { return robots_.at(index); }

int GameWorld::GetRobotIndexAt(Position position) const {
	for (int i = 0; i < GetRobotsCount(); ++i) {
		if (robots_[i].IsAlive() && robots_[i].GetPosition() == position) {
			return i;
		}
	}
	return -1;
}

std::string GameWorld::GetRobotLabel(int index) const {
	if (index == player_index_) {
		return "Игрок";
	}
	std::string type = robots_.at(index).IsEnemy() ? "Враг" : "Союзник";
	return type + " #" + std::to_string(index);
}

int GameWorld::GetFieldWidth() const { return field_.GetWidth(); }
int GameWorld::GetFieldHeight() const { return field_.GetHeight(); }
const Cell& GameWorld::GetCell(Position position) const { return field_.GetCell(position); }
bool GameWorld::IsInsideField(Position position) const { return field_.IsValidPosition(position); }
bool GameWorld::IsCellPassable(Position position) const { return field_.IsPassable(position); }

bool GameWorld::IsFactoryAt(Position position) const {
	for (const RobotFactory& factory : factories_) {
		if (factory.OccupiesPosition(position)) {
			return true;
		}
	}
	return false;
}

bool GameWorld::IsPositionOccupied(Position position) const {
	return GetRobotIndexAt(position) != -1 || IsFactoryAt(position);
}

MoveResult GameWorld::MoveRobot(int index, int delta_x, int delta_y) {
	Position target = robots_.at(index).GetPosition().Shifted(delta_x, delta_y);
	int occupant_index = -1;
	MoveResult result = PerformMove(index, target, delta_x, delta_y, occupant_index);
	ReportMove(index, target, occupant_index, result);
	return result;
}

MoveResult GameWorld::PerformMove(int index, Position target, int delta_x, int delta_y,
								  int& occupant_index) {
	Robot& robot = robots_[index];
	if (std::abs(delta_x) + std::abs(delta_y) != 1) {
		return MoveResult::kInvalidDirection;
	}
	if (!robot.IsAlive()) {
		return MoveResult::kRobotDestroyed;
	}
	if (robot.HasStatus(StatusType::kSlow)) {
		return MoveResult::kSlowed;
	}
	if (!field_.IsValidPosition(target)) {
		return MoveResult::kOutOfField;
	}
	if (!field_.IsPassable(target)) {
		return MoveResult::kImpassable;
	}
	if (IsFactoryAt(target)) {
		return MoveResult::kBlockedByFactory;
	}

	occupant_index = GetRobotIndexAt(target);
	if (occupant_index != -1) {
		if (!robot.SpendMovePoints(kInteractionMoveCost)) {
			return MoveResult::kNotEnoughMovePoints;
		}
		robot.InteractWith(robots_[occupant_index]);
		return MoveResult::kInteracted;
	}

	if (!robot.SpendMovePoints(field_.GetCell(target).GetMoveCost())) {
		return MoveResult::kNotEnoughMovePoints;
	}
	robot.SetPosition(target);
	std::shared_ptr<IStatus> status = field_.TakeRandomCellStatus(target);
	if (status != nullptr) {
		events_.Add(LogLevel::kGameInfo, GetRobotLabel(index) + " получил статус «" +
											 status->GetName() + "» от клетки " +
											 FormatPosition(target));
		robot.AddStatus(std::move(status));
	}
	return MoveResult::kMoved;
}

void GameWorld::ReportMove(int index, Position target, int occupant_index, MoveResult result) {
	std::string label = GetRobotLabel(index);
	if (result == MoveResult::kMoved) {
		events_.Add(LogLevel::kGameInfo, label + " переместился на " + FormatPosition(target));
	} else if (result == MoveResult::kInteracted) {
		events_.Add(LogLevel::kGameInfo,
					label + " взаимодействует с роботом: " + GetRobotLabel(occupant_index));
	} else if (index == player_index_) {
		events_.Add(LogLevel::kGameError,
					label + ": ход на " + FormatPosition(target) + " невозможен (" +
						result_describer_.Describe(result) + ")");
	}
}

bool GameWorld::IsPlayerAbilityLimitReached() const {
	return settings_.single_ability_use_per_turn && abilities_used_this_turn_ >= 1;
}

void GameWorld::CountPlayerAbilityUse() {
	++abilities_used_this_turn_;
}

bool GameWorld::CheckWin() const {
	for (const Robot& robot : robots_) {
		if (robot.IsEnemy() && robot.IsAlive()) {
			return false;
		}
	}
	return true;
}

bool GameWorld::CheckLose() const {
	return !robots_.at(player_index_).IsAlive();
}

void GameWorld::SpawnFactoryEnemies() {
	for (RobotFactory& factory : factories_) {
		if (factory.Tick()) {
			SpawnEnemyNear(factory);
		}
	}
}

void GameWorld::SpawnEnemyNear(const RobotFactory& factory) {
	for (const Position& occupied : factory.GetOccupiedPositions()) {
		for (int i = 0; i < kDirectionsCount; ++i) {
			Position candidate = occupied.Shifted(kDirectionX[i], kDirectionY[i]);
			if (field_.IsPassable(candidate) && !IsPositionOccupied(candidate)) {
				RobotData data = robot_spawner_.CreateEnemyData(factory_enemy_rank_);
				data.state.position = candidate;
				robots_.push_back(robot_spawner_.Restore(data));
				events_.Add(LogLevel::kGameInfo,
							"Завод создал врага: " +
								GetRobotLabel(static_cast<int>(robots_.size()) - 1) + " в " +
								FormatPosition(candidate));
				return;
			}
		}
	}
}

void GameWorld::EndTurn() {
	for (Robot& robot : robots_) {
		if (robot.IsAlive()) {
			robot.RestoreEnergy();
			robot.ResetMovePoints();
			robot.UpdateStatuses();
		}
	}
	abilities_used_this_turn_ = 0;
	if (settings_.random_status_each_turn && !CheckLose()) {
		std::vector<StatusType> types = status_factory_.GetAllTypes();
		StatusType type = types[static_cast<std::size_t>(std::rand()) % types.size()];
		std::shared_ptr<IStatus> status = status_factory_.CreateDefault(type);
		events_.Add(LogLevel::kGameInfo,
					"К игроку применён случайный статус: " + status->GetName());
		robots_[player_index_].AddStatus(std::move(status));
	}
	UpdateVisibility();
}

void GameWorld::UpdateVisibility() {
	const Robot& player = robots_.at(player_index_);
	field_.UpdateVisibility(player.GetPosition(), player.GetSightRange());
}

void GameWorld::RecordEvent(LogLevel level, const std::string& text) {
	events_.Add(level, text);
}

std::vector<GameEvent> GameWorld::TakeEvents() {
	return events_.TakeAll();
}

std::string GameWorld::FormatPosition(Position position) const {
	return "(" + std::to_string(position.GetX()) + ", " + std::to_string(position.GetY()) + ")";
}
