#pragma once

class Position {
public:
	Position();
	Position(int x, int y);

	int GetX() const;
	int GetY() const;

	Position Shifted(int delta_x, int delta_y) const;
	int DistanceTo(const Position& other) const;

	bool operator==(const Position& other) const;
	bool operator!=(const Position& other) const;

private:
	int x_;
	int y_;
};
