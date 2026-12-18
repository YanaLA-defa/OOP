#include "bot_controller.h"

#include <cstdlib>

#include "game_world.h"

namespace {
const int kTeleportMinDistance = 2;
}

void BotController::TakeTurn(GameWorld& world, int robot_index) {
	int target_index = FindNearestOpponent(world, robot_index);
	UseAbilities(world, robot_index, target_index);
	MoveTowards(world, robot_index, target_index);
}

int BotController::FindNearestOpponent(const GameWorld& world, int robot_index) const {
	const Robot& robot = world.GetRobot(robot_index);
	int nearest_index = -1;
	int nearest_distance = 0;
	for (int i = 0; i < world.GetRobotsCount(); ++i) {
		const Robot& other = world.GetRobot(i);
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

void BotController::UseAbilities(GameWorld& world, int robot_index, int target_index) {
	Robot& robot = world.GetRobotRef(robot_index);
	for (int slot = 0; slot < robot.GetAbilityCount(); ++slot) {
		std::string name = robot.GetAbility(slot).GetName();
		switch (robot.GetAbility(slot).GetType()) {
			case AbilityType::kHeal:
				while (robot.GetHealth() < robot.GetMaxHealth() &&
					   robot.UseSelfAbility(world, slot) == AbilityUseResult::kUsed) {
					world.RecordEvent(LogLevel::kGameInfo, world.GetRobotLabel(robot_index) +
															   " применил способность: " + name);
				}
				break;
			case AbilityType::kTeleport:
				if (target_index != -1) {
					Position goal = world.GetRobot(target_index).GetPosition();
					while (robot.GetPosition().DistanceTo(goal) > kTeleportMinDistance &&
						   TryTeleportTowards(world, robot_index, slot, goal)) {
					}
				}
				break;
			default:
				break;
		}
	}
}

bool BotController::TryTeleportTowards(GameWorld& world, int robot_index, int ability_slot,
									   Position goal) {
	Robot& robot = world.GetRobotRef(robot_index);
	std::optional<int> range = robot.GetTargetedAbilityRange(ability_slot);
	if (!range.has_value()) {
		return false;
	}
	Position current = robot.GetPosition();
	Position best = current;
	int best_distance = current.DistanceTo(goal);
	for (int delta_x = -*range; delta_x <= *range; ++delta_x) {
		for (int delta_y = -*range; delta_y <= *range; ++delta_y) {
			Position candidate = current.Shifted(delta_x, delta_y);
			if (current.DistanceTo(candidate) > *range) {
				continue;
			}
			if (!world.IsCellPassable(candidate) || world.IsPositionOccupied(candidate)) {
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
	std::string name = robot.GetAbility(ability_slot).GetName();
	if (robot.UseTargetedAbility(world, ability_slot, best) != AbilityUseResult::kUsed) {
		return false;
	}
	world.RecordEvent(LogLevel::kGameInfo,
					  world.GetRobotLabel(robot_index) + " применил способность: " + name +
						  " (цель: " + std::to_string(best.GetX()) + ", " +
						  std::to_string(best.GetY()) + ")");
	return true;
}

void BotController::MoveTowards(GameWorld& world, int robot_index, int target_index) {
	if (target_index == -1) {
		return;
	}
	Robot& robot = world.GetRobotRef(robot_index);
	while (robot.IsAlive() && robot.GetCurrentMovePoints() > 0) {
		Position to = world.GetRobot(target_index).GetPosition();
		if (StepTowards(world, robot_index, robot.GetPosition(), to) != MoveResult::kMoved) {
			return;
		}
	}
}

MoveResult BotController::StepTowards(GameWorld& world, int robot_index, Position from,
									  Position to) {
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
	MoveResult result = MoveResult::kImpassable;
	if (first_x != 0 || first_y != 0) {
		result = world.MoveRobot(robot_index, first_x, first_y);
	}
	bool is_blocked = result != MoveResult::kMoved && result != MoveResult::kInteracted;
	if (is_blocked && (second_x != 0 || second_y != 0)) {
		result = world.MoveRobot(robot_index, second_x, second_y);
	}
	return result;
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
