#include "game.h"

#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace {
const int kAllyCount = 2;
const int kEnemyCount = 3;
const int kFactorySpawnInterval = 5;
const int kFactoryOffsetFromCorner = 3;
const int kMaxPlacementAttempts = 1000;
const int kInteractionMoveCost = 1;
const int kDirectionsCount = 4;
const int kDirectionX[kDirectionsCount] = {0, 0, -1, 1};
const int kDirectionY[kDirectionsCount] = {-1, 1, 0, 0};
}

Game::Game(GameField field, Renderer* renderer, ConsoleInput* input)
	: field_(std::move(field)),
	  renderer_(renderer),
	  player_controller_(input),
	  player_index_(0) {
	if (renderer == nullptr) {
		throw std::invalid_argument("Renderer must not be null");
	}
}

void Game::Run() {
	SetUpRobots(player_controller_.ChooseStartAbility());
	Render();
	while (true) {
		player_controller_.TakeTurn(*this);
		if (IsGameOver()) {
			break;
		}
		ProcessBotsTurn();
		SpawnFactoryEnemies();
		EndTurn();
		UpdateVisibility();
		if (IsGameOver()) {
			break;
		}
		Render();
	}
	ShowMessage(CheckWin() ? "Победа! Все враги уничтожены." : "Поражение: ваш робот уничтожен.");
	Render();
}

int Game::GetPlayerIndex() const { return player_index_; }
int Game::GetRobotsCount() const { return static_cast<int>(robots_.size()); }
const Robot& Game::GetRobot(int index) const { return robots_.at(index); }
Robot& Game::GetRobotRef(int index) { return robots_.at(index); }

int Game::GetRobotIndexAt(Position position) const {
	for (int i = 0; i < GetRobotsCount(); ++i) {
		if (robots_[i].IsAlive() && robots_[i].GetPosition() == position) {
			return i;
		}
	}
	return -1;
}

int Game::GetFieldWidth() const { return field_.GetWidth(); }
int Game::GetFieldHeight() const { return field_.GetHeight(); }
const Cell& Game::GetCell(Position position) const { return field_.GetCell(position); }
bool Game::IsCellPassable(Position position) const { return field_.IsPassable(position); }

bool Game::IsFactoryAt(Position position) const {
	for (const RobotFactory& factory : factories_) {
		if (factory.OccupiesPosition(position)) {
			return true;
		}
	}
	return false;
}

bool Game::IsPositionOccupied(Position position) const {
	return GetRobotIndexAt(position) != -1 || IsFactoryAt(position);
}

MoveResult Game::MoveRobot(int index, int delta_x, int delta_y) {
	Robot& robot = robots_.at(index);
	if (std::abs(delta_x) + std::abs(delta_y) != 1) {
		return MoveResult::kBlocked;
	}
	// Замедленный робот не может двигаться.
	if (!robot.IsAlive() || robot.HasStatus(StatusType::kSlow)) {
		return MoveResult::kBlocked;
	}
	Position target = robot.GetPosition().Shifted(delta_x, delta_y);
	if (!field_.IsPassable(target) || IsFactoryAt(target)) {
		return MoveResult::kBlocked;
	}

	int occupant_index = GetRobotIndexAt(target);
	if (occupant_index != -1) {
		if (!robot.SpendMovePoints(kInteractionMoveCost)) {
			return MoveResult::kBlocked;
		}
		robot.InteractWith(robots_[occupant_index]);
		return MoveResult::kInteracted;
	}

	if (!robot.SpendMovePoints(field_.GetCell(target).GetMoveCost())) {
		return MoveResult::kBlocked;
	}
	robot.SetPosition(target);
	// Клетка накладывает на робота один свой случайный статус и теряет его.
	robot.AddStatus(field_.TakeRandomCellStatus(target));
	return MoveResult::kMoved;
}

bool Game::CheckWin() const {
	for (const Robot& robot : robots_) {
		if (robot.IsEnemy() && robot.IsAlive()) {
			return false;
		}
	}
	return true;
}

bool Game::CheckLose() const {
	return !robots_.at(player_index_).IsAlive();
}

void Game::Render() const {
	renderer_->Render(*this);
}

void Game::ShowMessage(const std::string& message) {
	renderer_->ShowMessage(message);
}

void Game::CycleRenderMode() {
	renderer_->CycleMode();
}

void Game::SetUpRobots(AbilityType start_ability) {
	AddRobot(robot_spawner_.CreatePlayer(start_ability), field_.GetStartPosition());
	player_index_ = 0;

	factories_.push_back(
		RobotFactory(Position(field_.GetWidth() - kFactoryOffsetFromCorner,
							  field_.GetHeight() - kFactoryOffsetFromCorner),
					 kFactorySpawnInterval));

	for (int i = 0; i < kAllyCount; ++i) {
		TryPlaceAtRandomPosition(robot_spawner_.CreateAlly());
	}
	for (int i = 0; i < kEnemyCount; ++i) {
		TryPlaceAtRandomPosition(robot_spawner_.CreateEnemy());
	}
	UpdateVisibility();
}

void Game::AddRobot(Robot robot, Position position) {
	robot.SetPosition(position);
	robots_.push_back(std::move(robot));
}

// Ставит робота на случайную свободную проходимую клетку. Если не нашлось - робот не создаётся.
bool Game::TryPlaceAtRandomPosition(Robot robot) {
	for (int attempt = 0; attempt < kMaxPlacementAttempts; ++attempt) {
		Position position(std::rand() % field_.GetWidth(), std::rand() % field_.GetHeight());
		if (field_.IsPassable(position) && !IsPositionOccupied(position)) {
			AddRobot(std::move(robot), position);
			return true;
		}
	}
	return false;
}

void Game::ProcessBotsTurn() {
	for (int i = 0; i < GetRobotsCount(); ++i) {
		if (i != player_index_ && robots_[i].IsAlive()) {
			bot_controller_.TakeTurn(*this, i);
		}
	}
}

void Game::SpawnFactoryEnemies() {
	for (RobotFactory& factory : factories_) {
		if (factory.Tick()) {
			SpawnEnemyNear(factory);
		}
	}
}

// Враг появляется на первой свободной проходимой клетке рядом с заводом.
void Game::SpawnEnemyNear(const RobotFactory& factory) {
	for (const Position& occupied : factory.GetOccupiedPositions()) {
		for (int i = 0; i < kDirectionsCount; ++i) {
			Position candidate = occupied.Shifted(kDirectionX[i], kDirectionY[i]);
			if (field_.IsPassable(candidate) && !IsPositionOccupied(candidate)) {
				AddRobot(robot_spawner_.CreateEnemy(), candidate);
				return;
			}
		}
	}
}

// В конце хода каждый живой робот восстанавливает энергию и очки движения, обновляются статусы.
void Game::EndTurn() {
	for (Robot& robot : robots_) {
		if (robot.IsAlive()) {
			robot.RestoreEnergy();
			robot.ResetMovePoints();
			robot.UpdateStatuses();
		}
	}
}

void Game::UpdateVisibility() {
	const Robot& player = robots_.at(player_index_);
	field_.UpdateVisibility(player.GetPosition(), player.GetSightRange());
}

bool Game::IsGameOver() const {
	return CheckWin() || CheckLose();
}
