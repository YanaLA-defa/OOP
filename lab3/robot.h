#pragma once

#include <memory>
#include <optional>
#include <string>

#include "ability_collection.h"
#include "ability_type.h"
#include "ability_use_result.h"
#include "i_ability.h"
#include "i_status.h"
#include "position.h"
#include "robot_data.h"
#include "robot_state.h"
#include "status_collection.h"
#include "status_factory.h"
#include "status_type.h"

class GameWorld;

class Robot {
public:
	explicit Robot(const RobotState& state);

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
	int GetRank() const;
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
	void AddExp(int amount);
	void RaiseRank();
	void ResetMovePoints();
	bool SpendMovePoints(int amount);

	void AddAbility(std::shared_ptr<IAbility> ability);
	bool HasAbility(AbilityType type) const;
	int GetAbilityCount() const;
	const IAbility& GetAbility(int slot) const;
	bool IsAbilityTargeted(int slot) const;
	std::optional<int> GetTargetedAbilityRange(int slot) const;
	void UpgradeAbility(int slot);
	AbilityUseResult UseSelfAbility(GameWorld& world, int slot);
	AbilityUseResult UseTargetedAbility(GameWorld& world, int slot, Position target_position);

	void AddStatus(std::shared_ptr<IStatus> status);
	void UpdateStatuses();
	bool HasStatus(StatusType type) const;
	bool HasAnyStatus() const;
	std::string GetStatusesString() const;

	bool HasPendingLevelUp() const;
	void ConsumeLevelUp();

	RobotData Describe() const;

private:
	AbilityUseResult CheckAbilityUsable(const IAbility& ability);
	template <typename UseFunction>
	AbilityUseResult PerformAbility(const IAbility& ability, UseFunction use);
	void SpendEnergy(int amount);

	int health_;
	int max_health_;
	int attack_;
	int energy_;
	int max_energy_;
	int exp_;
	int exp_to_level_;
	int rank_;
	int speed_;
	int move_points_;
	int sight_range_;
	bool is_enemy_;
	int pending_level_ups_;
	Position position_;
	AbilityCollection abilities_;
	StatusCollection statuses_;
	StatusFactory status_factory_;
};
