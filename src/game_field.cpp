#include "game_field.h"

#include <cstdlib>
#include <stdexcept>
#include <utility>

#include "burn_status.h"
#include "overload_status.h"
#include "slow_status.h"

namespace {
const int kMinSize = 5;
const int kMaxSize = 30;
const int kPercentRange = 100;
const int kWallChancePercent = 10;
const int kHardTerrainChancePercent = 10;
const int kHardTerrainCost = 3;
const int kNormalCost = 1;
const int kTwoStatusesChancePercent = 5;
const int kOneStatusChancePercent = 10;
const int kStatusKindsCount = 3;
const int kSlowDuration = 1;
const int kBurnDuration = 3;
const int kBurnDamage = 5;
const int kStartCoordinate = 1;
}  

GameField::GameField(int width, int height) : width_(width), height_(height) {
	CheckSize(width, "width");
	CheckSize(height, "height");
	Generate();
}

void GameField::CheckSize(int size, const std::string& name) const {
	if (size < kMinSize || size > kMaxSize) {
		throw std::invalid_argument("Field " + name + " must be between " +
									std::to_string(kMinSize) + " and " +
									std::to_string(kMaxSize));
	}
}

void GameField::Generate() {
	grid_.reserve(height_);
	for (int y = 0; y < height_; ++y) {
		std::vector<Cell> row;
		row.reserve(width_);
		for (int x = 0; x < width_; ++x) {
			row.push_back(CreateRandomCell(Position(x, y)));
		}
		grid_.push_back(std::move(row));
	}
}

bool GameField::IsBorder(Position position) const {
	return position.GetX() == 0 || position.GetY() == 0 ||
		   position.GetX() == width_ - 1 || position.GetY() == height_ - 1;
}

Cell GameField::CreateRandomCell(Position position) {
	if (IsBorder(position)) {
		return Cell(false, kNormalCost);
	}
	if (position == GetStartPosition()) {
		return Cell(true, kNormalCost);
	}
	if (std::rand() % kPercentRange < kWallChancePercent) {
		return Cell(false, kNormalCost);
	}
	bool is_hard = std::rand() % kPercentRange < kHardTerrainChancePercent;
	Cell cell(true, is_hard ? kHardTerrainCost : kNormalCost);
	AddRandomStatuses(cell);
	return cell;
}

void GameField::AddRandomStatuses(Cell& cell) {
	int roll = std::rand() % kPercentRange;
	int statuses_count = 0;
	if (roll < kTwoStatusesChancePercent) {
		statuses_count = 2;
	} else if (roll < kTwoStatusesChancePercent + kOneStatusChancePercent) {
		statuses_count = 1;
	}
	for (int i = 0; i < statuses_count; ++i) {
		cell.AddStatus(CreateRandomStatus());
	}
}

std::unique_ptr<IStatus> GameField::CreateRandomStatus() {
	switch (std::rand() % kStatusKindsCount) {
		case 0:
			return std::make_unique<SlowStatus>(kSlowDuration);
		case 1:
			return std::make_unique<BurnStatus>(kBurnDuration, kBurnDamage);
		default:
			return std::make_unique<OverloadStatus>();
	}
}

int GameField::GetWidth() const { return width_; }
int GameField::GetHeight() const { return height_; }

Position GameField::GetStartPosition() const {
	return Position(kStartCoordinate, kStartCoordinate);
}

bool GameField::IsValidPosition(Position position) const {
	return position.GetX() >= 0 && position.GetX() < width_ && position.GetY() >= 0 &&
		   position.GetY() < height_;
}

bool GameField::IsPassable(Position position) const {
	return IsValidPosition(position) && GetCell(position).IsPassable();
}

const Cell& GameField::GetCell(Position position) const {
	if (!IsValidPosition(position)) {
		throw std::out_of_range("Position is outside of the field");
	}
	return grid_[position.GetY()][position.GetX()];
}

std::unique_ptr<IStatus> GameField::TakeRandomCellStatus(Position position) {
	if (!IsValidPosition(position)) {
		throw std::out_of_range("Position is outside of the field");
	}
	return grid_[position.GetY()][position.GetX()].PopRandomStatus();
}

void GameField::UpdateVisibility(Position center, int sight_range) {
	for (auto& row : grid_) {
		for (Cell& cell : row) {
			cell.SetVisible(false);
		}
	}
	for (int y = center.GetY() - sight_range; y <= center.GetY() + sight_range; ++y) {
		for (int x = center.GetX() - sight_range; x <= center.GetX() + sight_range; ++x) {
			if (IsValidPosition(Position(x, y))) {
				grid_[y][x].SetVisible(true);
			}
		}
	}
}
