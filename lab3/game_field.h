#pragma once

#include <memory>
#include <string>
#include <vector>

#include "cell.h"
#include "cell_data.h"
#include "position.h"

class GameField {
public:
	GameField(int width, int height, const std::vector<CellData>& cells);

	int GetWidth() const;
	int GetHeight() const;

	bool IsValidPosition(Position position) const;
	bool IsPassable(Position position) const;
	const Cell& GetCell(Position position) const;

	std::shared_ptr<IStatus> TakeRandomCellStatus(Position position);
	void UpdateVisibility(Position center, int sight_range);

	std::vector<CellData> Describe() const;

private:
	void CheckSize(int size, const std::string& dimension) const;

	int width_;
	int height_;
	std::vector<std::vector<Cell>> grid_;
};
