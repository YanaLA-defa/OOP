#include "cell.h"

#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <utility>

Cell::Cell(bool is_passable, int move_cost)
	: is_passable_(is_passable),
	  move_cost_(move_cost),
	  is_visible_(false),
	  is_discovered_(false) {
	if (move_cost < 1) {
		throw std::invalid_argument("Стоимость клетки должна быть не меньше 1");
	}
}

bool Cell::IsPassable() const { return is_passable_; }
bool Cell::IsVisible() const { return is_visible_; }
bool Cell::IsDiscovered() const { return is_discovered_; }
int Cell::GetMoveCost() const { return move_cost_; }

void Cell::SetVisible(bool is_visible) {
	is_visible_ = is_visible;
	if (is_visible) {
		is_discovered_ = true;
	}
}

void Cell::MarkDiscovered() {
	is_discovered_ = true;
}

void Cell::AddStatus(std::shared_ptr<IStatus> status) {
	if (status != nullptr) {
		statuses_.push_back(std::move(status));
	}
}

std::shared_ptr<IStatus> Cell::PopRandomStatus() {
	if (statuses_.empty()) {
		return nullptr;
	}
	std::size_t index = static_cast<std::size_t>(std::rand()) % statuses_.size();
	std::shared_ptr<IStatus> status = std::move(statuses_[index]);
	statuses_.erase(statuses_.begin() + static_cast<std::ptrdiff_t>(index));
	return status;
}

bool Cell::HasStatuses() const {
	return !statuses_.empty();
}

CellData Cell::Describe() const {
	CellData data;
	data.is_passable = is_passable_;
	data.move_cost = move_cost_;
	data.is_discovered = is_discovered_;
	for (const auto& status : statuses_) {
		data.statuses.push_back(status->Describe());
	}
	return data;
}
