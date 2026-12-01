#include "bot_controller.h"

#include <cstdlib>
#include <vector>

#include "game.h"

namespace {
const int kTeleportMinDistance = 2;
}

// За ход робот применяет способности (пока хватает энергии), затем идёт к ближайшему противнику.
void BotController::TakeTurn(Game& game, int robot_index) {
	int target_index = FindNearestOpponent(game, robot_index);
	UseAbilities(game, robot_index, target_index);
	MoveTowards(game, robot_index, target_index);
}

int BotController::FindNearestOpponent(const Game& game, int robot_index) const {
	const Robot& robot = game.GetRobot(robot_index);
	int nearest_index = -1;
	int nearest_distance = 0;
	for (int i = 0; i < game.GetRobotsCount(); ++i) {
		const Robot& other = game.GetRobot(i);
		if (!other.IsAlive() || other.IsEnemy() == robot.IsEnemy()) {
			continue;
		}
		int distance = robot.GetPosition().DistanceTo(other.GetPosition());
		if (nearest_index == -1 || distance < nearest_distance) {
			nearest_index = i;
			nearest_distance = distance;
		}
	}
	return nearest_index;
}

void BotController::UseAbilities(Game& game, int robot_index, int target_index) {
	Robot& robot = game.GetRobotRef(robot_index);
	std::vector<IAbility*> abilities = robot.GetAbilities();
	for (int i = 0; i < static_cast<int>(abilities.size()); ++i) {
		switch (abilities[i]->GetType()) {
			case AbilityType::kHeal:
				while (robot.GetHealth() < robot.GetMaxHealth() &&
					   robot.UseAbility(game, i, robot.GetPosition())) {
				}
				break;
			case AbilityType::kTeleport:
				if (target_index != -1) {
					Position goal = game.GetRobot(target_index).GetPosition();
					while (robot.GetPosition().DistanceTo(goal) > kTeleportMinDistance &&
						   TryTeleportTowards(game, robot_index, i, goal)) {
					}
				}
				break;
			default:
				break;
		}
	}
}

// Телепортируется на клетку в радиусе способности, которая ближе всего к цели.
bool BotController::TryTeleportTowards(Game& game, int robot_index, int ability_index,
									   Position goal) {
	Robot& robot = game.GetRobotRef(robot_index);
	int range = robot.GetAbilities()[ability_index]->GetRange();
	Position current = robot.GetPosition();
	Position best = current;
	int best_distance = current.DistanceTo(goal);
	for (int delta_x = -range; delta_x <= range; ++delta_x) {
		for (int delta_y = -range; delta_y <= range; ++delta_y) {
			Position candidate = current.Shifted(delta_x, delta_y);
			if (current.DistanceTo(candidate) > range) {
				continue;
			}
			if (!game.IsCellPassable(candidate) || game.IsPositionOccupied(candidate)) {
				continue;
			}
			int distance = candidate.DistanceTo(goal);
			if (distance < best_distance) {
				best = candidate;
				best_distance = distance;
			}
		}
	}
	if (best == current) {
		return false;
	}
	return robot.UseAbility(game, ability_index, best);
}

// Идёт по оси с наибольшим расстоянием, а если путь закрыт - по другой оси.
void BotController::MoveTowards(Game& game, int robot_index, int target_index) {
	if (target_index == -1) {
		return;
	}
	Robot& robot = game.GetRobotRef(robot_index);
	while (robot.IsAlive() && robot.GetCurrentMovePoints() > 0) {
		Position from = robot.GetPosition();
		Position to = game.GetRobot(target_index).GetPosition();
		int distance_x = to.GetX() - from.GetX();
		int distance_y = to.GetY() - from.GetY();

		int first_x = 0;
		int first_y = 0;
		int second_x = 0;
		int second_y = 0;
		if (std::abs(distance_x) >= std::abs(distance_y)) {
			first_x = GetSign(distance_x);
			second_y = GetSign(distance_y);
		} else {
			first_y = GetSign(distance_y);
			second_x = GetSign(distance_x);
		}

		MoveResult result = MoveResult::kBlocked;
		if (first_x != 0 || first_y != 0) {
			result = game.MoveRobot(robot_index, first_x, first_y);
		}
		if (result == MoveResult::kBlocked && (second_x != 0 || second_y != 0)) {
			result = game.MoveRobot(robot_index, second_x, second_y);
		}
		if (result != MoveResult::kMoved) {
			return;
		}
	}
}

int BotController::GetSign(int value) const {
	if (value > 0) {
		return 1;
	}
	if (value < 0) {
		return -1;
	}
	return 0;
}
