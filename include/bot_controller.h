#pragma once

#include "position.h"

class Game;

// ИИ роботов под управлением компьютера (враги и союзники).
class BotController {
public:
	void TakeTurn(Game& game, int robot_index);

private:
	int FindNearestOpponent(const Game& game, int robot_index) const;
	void UseAbilities(Game& game, int robot_index, int target_index);
	bool TryTeleportTowards(Game& game, int robot_index, int ability_index,
							Position goal);
	void MoveTowards(Game& game, int robot_index, int target_index);
	int GetSign(int value) const;
};
