#pragma once

#include <memory>
#include <string>
#include <vector>

#include "cell.h"
#include "position.h"

class GameField {
public:
	// Допустимый размер поля задан константами класса, обойти проверку нельзя.
	GameField(int width, int height);

	int GetWidth() const;
	int GetHeight() const;
	Position GetStartPosition() const;

	bool IsValidPosition(Position position) const;
	bool IsPassable(Position position) const;
	const Cell& GetCell(Position position) const;

	// Забирает один случайный статус клетки (после этого он с клетки пропадает).
	std::unique_ptr<IStatus> TakeRandomCellStatus(Position position);
	void UpdateVisibility(Position center, int sight_range);

private:
	void CheckSize(int size, const std::string& name) const;
	void Generate();
	bool IsBorder(Position position) const;
	Cell CreateRandomCell(Position position);
	void AddRandomStatuses(Cell& cell);
	std::unique_ptr<IStatus> CreateRandomStatus();

	int width_;
	int height_;
	std::vector<std::vector<Cell>> grid_;
};
