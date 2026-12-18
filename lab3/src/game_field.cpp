#include "game_field.h"

#include <stdexcept>
#include <utility>

#include "status_factory.h"

namespace {
const int kMinSize = 5;
const int kMaxSize = 30;
}

GameField::GameField(int width, int height, const std::vector<CellData>& cells)
	: width_(width), height_(height) {
	CheckSize(width, "ширине");
	CheckSize(height, "высоте");
	if (cells.size() != static_cast<std::size_t>(width) * static_cast<std::size_t>(height)) {
		throw std::invalid_argument("Число клеток не соответствует размеру поля");
	}
	StatusFactory status_factory;
	grid_.reserve(height_);
	for (int y = 0; y < height_; ++y) {
		std::vector<Cell> row;
		row.reserve(width_);
		for (int x = 0; x < width_; ++x) {
			const CellData& data = cells[static_cast<std::size_t>(y) * width_ + x];
			Cell cell(data.is_passable, data.move_cost);
			for (const StatusData& status : data.statuses) {
				cell.AddStatus(status_factory.Create(status));
			}
			if (data.is_discovered) {
				cell.MarkDiscovered();
			}
			row.push_back(std::move(cell));
		}
		grid_.push_back(std::move(row));
	}
}

void GameField::CheckSize(int size, const std::string& dimension) const {
	if (size < kMinSize || size > kMaxSize) {
		throw std::invalid_argument("Размер поля по " + dimension + " должен быть от " +
									std::to_string(kMinSize) + " до " + std::to_string(kMaxSize));
	}
}

int GameField::GetWidth() const { return width_; }
int GameField::GetHeight() const { return height_; }

bool GameField::IsValidPosition(Position position) const {
	return position.GetX() >= 0 && position.GetX() < width_ && position.GetY() >= 0 &&
		   position.GetY() < height_;
}

bool GameField::IsPassable(Position position) const {
	return IsValidPosition(position) && GetCell(position).IsPassable();
}

const Cell& GameField::GetCell(Position position) const {
	if (!IsValidPosition(position)) {
		throw std::out_of_range("Позиция находится вне поля");
	}
	return grid_[position.GetY()][position.GetX()];
}

std::shared_ptr<IStatus> GameField::TakeRandomCellStatus(Position position) {
	if (!IsValidPosition(position)) {
		throw std::out_of_range("Позиция находится вне поля");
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

std::vector<CellData> GameField::Describe() const {
	std::vector<CellData> cells;
	for (const auto& row : grid_) {
		for (const Cell& cell : row) {
			cells.push_back(cell.Describe());
		}
	}
	return cells;
}
