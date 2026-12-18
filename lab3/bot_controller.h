#pragma once

#include "move_result.h"
#include "position.h"

class GameWorld;

class BotController {
public:
	void TakeTurn(GameWorld& world, int robot_index);

private:
	int FindNearestOpponent(const GameWorld& world, int robot_index) const;
	void UseAbilities(GameWorld& world, int robot_index, int target_index);
	bool TryTeleportTowards(GameWorld& world, int robot_index, int ability_slot, Position goal);
	void MoveTowards(GameWorld& world, int robot_index, int target_index);
	MoveResult StepTowards(GameWorld& world, int robot_index, Position from, Position to);
	int GetSign(int value) const;
};
