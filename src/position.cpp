#include "position.h"

#include <cstdlib>

Position::Position() : x_(0), y_(0) {}

Position::Position(int x, int y) : x_(x), y_(y) {}

int Position::GetX() const {
	return x_;
}

int Position::GetY() const {
	return y_;
}

Position Position::Shifted(int delta_x, int delta_y) const {
	return Position(x_ + delta_x, y_ + delta_y);
}

int Position::DistanceTo(const Position& other) const {
	return std::abs(x_ - other.x_) + std::abs(y_ - other.y_);
}

bool Position::operator==(const Position& other) const {
	return x_ == other.x_ && y_ == other.y_;
}

bool Position::operator!=(const Position& other) const {
	return !(*this == other);
}
