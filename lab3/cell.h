#pragma once

#include <memory>
#include <vector>

#include "cell_data.h"
#include "i_status.h"

class Cell {
public:
	Cell(bool is_passable, int move_cost);

	Cell(const Cell&) = delete;
	Cell& operator=(const Cell&) = delete;
	Cell(Cell&&) = default;
	Cell& operator=(Cell&&) = default;

	bool IsPassable() const;
	int GetMoveCost() const;

	bool IsVisible() const;
	bool IsDiscovered() const;
	void SetVisible(bool is_visible);
	void MarkDiscovered();

	void AddStatus(std::shared_ptr<IStatus> status);
	std::shared_ptr<IStatus> PopRandomStatus();
	bool HasStatuses() const;

	CellData Describe() const;

private:
	bool is_passable_;
	int move_cost_;
	bool is_visible_;
	bool is_discovered_;
	std::vector<std::shared_ptr<IStatus>> statuses_;
};
