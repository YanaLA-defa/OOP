#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ability_type.h"
#include "i_ability.h"
#include "i_status.h"
#include "position.h"
#include "robot_stats.h"
#include "status_type.h"

class Game;

class Robot {
public:
	Robot(bool is_enemy, const RobotStats& stats);

	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;
	Robot(Robot&&) = default;
	Robot& operator=(Robot&&) = default;

	int GetHealth() const;
	int GetMaxHealth() const;
	int GetAttack() const;
	int GetEnergy() const;
	int GetMaxEnergy() const;
	int GetExp() const;
	int GetExpToLevel() const;
	int GetSpeed() const;
	int GetCurrentMovePoints() const;
	int GetSightRange() const;
	bool IsEnemy() const;
	bool IsAlive() const;

	Position GetPosition() const;
	void SetPosition(Position position);

	void SetHealth(int health);
	void TakeDamage(int damage);
	void Heal(int amount);
	void DealDamageTo(Robot& target, int damage);
	void InteractWith(Robot& other);

	void RestoreEnergy();
	bool SpendEnergy(int amount);
	void AddExp(int amount);
	void ResetMovePoints();
	bool SpendMovePoints(int amount);

	void AddAbility(std::unique_ptr<IAbility> ability);
	bool HasAbility(AbilityType type) const;
	std::vector<IAbility*> GetAbilities();
	bool UseAbility(Game& game, int ability_index, Position target_position);

	void AddStatus(std::unique_ptr<IStatus> status);
	void UpdateStatuses();
	bool HasStatus(StatusType type) const;
	void ClearStatus(StatusType type);
	bool HasAnyStatus() const;
	std::string GetStatusesString() const;

	bool HasPendingLevelUp() const;
	void ConsumeLevelUp();

private:
	void LevelUp();
	void RemoveExpiredStatuses();

	int health_;
	int max_health_;
	int attack_;
	int energy_;
	int max_energy_;
	int exp_;
	int exp_to_level_;
	int speed_;
	int move_points_;
	int sight_range_;
	bool is_enemy_;
	int pending_level_ups_;
	Position position_;
	std::vector<std::unique_ptr<IAbility>> abilities_;
	std::vector<std::unique_ptr<IStatus>> statuses_;
};
