#pragma once

#include <memory>
#include <vector>

#include "i_status.h"

class Cell {
public:
	Cell();
	Cell(bool is_passable, int move_cost);

	Cell(const Cell&) = delete;
	Cell& operator=(const Cell&) = delete;
	Cell(Cell&&) = default;
	Cell& operator=(Cell&&) = default;

	bool IsPassable() const;
	int GetMoveCost() const;

	// Видна сейчас.
	bool IsVisible() const;
	// Когда-либо была увидена игроком.
	bool IsDiscovered() const;
	void SetVisible(bool is_visible);

	void AddStatus(std::unique_ptr<IStatus> status);
	std::unique_ptr<IStatus> PopRandomStatus();
	bool HasStatuses() const;

private:
	bool is_passable_;
	int move_cost_;
	bool is_visible_;
	bool is_discovered_;
	std::vector<std::unique_ptr<IStatus>> statuses_;
};
