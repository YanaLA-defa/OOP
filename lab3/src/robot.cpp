#include "robot.h"

#include <algorithm>
#include <stdexcept>

namespace {
const int kKillExp = 25;
const int kRankHealthBonus = 10;
const int kRankAttackBonus = 2;
const int kEnergyRestoreDivisor = 4;
}

Robot::Robot(const RobotState& state)
	: health_(state.stats.health),
	  max_health_(state.stats.max_health),
	  attack_(state.stats.attack),
	  energy_(state.stats.energy),
	  max_energy_(state.stats.max_energy),
	  exp_(state.stats.exp),
	  exp_to_level_(state.stats.exp_to_level),
	  rank_(state.rank),
	  speed_(state.stats.speed),
	  move_points_(state.move_points),
	  sight_range_(state.stats.sight_range),
	  is_enemy_(state.is_enemy),
	  pending_level_ups_(state.pending_level_ups),
	  position_(state.position) {
	if (max_health_ <= 0 || health_ < 0 || health_ > max_health_ || max_energy_ <= 0 ||
		energy_ < 0 || energy_ > max_energy_ || attack_ < 0 || speed_ < 0 || sight_range_ < 0 ||
		exp_ < 0 || exp_to_level_ <= 0 || exp_ >= exp_to_level_ || rank_ < 1 ||
		move_points_ < 0 || move_points_ > speed_ || pending_level_ups_ < 0) {
		throw std::invalid_argument("Некорректные данные робота");
	}
}

int Robot::GetHealth() const { return health_; }
int Robot::GetMaxHealth() const { return max_health_; }
int Robot::GetAttack() const { return attack_; }
int Robot::GetEnergy() const { return energy_; }
int Robot::GetMaxEnergy() const { return max_energy_; }
int Robot::GetExp() const { return exp_; }
int Robot::GetExpToLevel() const { return exp_to_level_; }
int Robot::GetRank() const { return rank_; }
int Robot::GetCurrentMovePoints() const { return move_points_; }
int Robot::GetSightRange() const { return sight_range_; }
bool Robot::IsEnemy() const { return is_enemy_; }
bool Robot::IsAlive() const { return health_ > 0; }

Position Robot::GetPosition() const {
	return position_;
}

void Robot::SetPosition(Position position) {
	position_ = position;
}

void Robot::SetHealth(int health) {
	health_ = std::max(0, std::min(health, max_health_));
}

void Robot::TakeDamage(int damage) {
	if (damage <= 0) {
		return;
	}
	SetHealth(health_ - statuses_.AbsorbDamage(damage));
}

void Robot::Heal(int amount) {
	if (amount <= 0 || !IsAlive()) {
		return;
	}
	int overflow = health_ + amount - max_health_;
	if (overflow > 0) {
		health_ = max_health_;
		AddStatus(status_factory_.Create(StatusData{StatusType::kShield, overflow, 0}));
	} else {
		health_ += amount;
	}
}

void Robot::DealDamageTo(Robot& target, int damage) {
	bool was_alive = target.IsAlive();
	target.TakeDamage(damage);
	if (was_alive && !target.IsAlive()) {
		AddExp(kKillExp);
	}
}

void Robot::InteractWith(Robot& other) {
	if (is_enemy_ != other.is_enemy_) {
		DealDamageTo(other, attack_);
	} else {
		other.Heal(attack_);
	}
}

void Robot::RestoreEnergy() {
	energy_ = std::min(max_energy_, energy_ + max_energy_ / kEnergyRestoreDivisor);
}

void Robot::SpendEnergy(int amount) {
	energy_ = std::max(0, energy_ - amount);
}

void Robot::AddExp(int amount) {
	if (amount <= 0) {
		return;
	}
	exp_ += amount;
	while (exp_ >= exp_to_level_) {
		exp_ -= exp_to_level_;
		RaiseRank();
		++pending_level_ups_;
	}
}

void Robot::RaiseRank() {
	++rank_;
	max_health_ += kRankHealthBonus;
	attack_ += kRankAttackBonus;
	health_ = max_health_;
}

void Robot::ResetMovePoints() {
	move_points_ = speed_;
}

bool Robot::SpendMovePoints(int amount) {
	if (amount < 0 || move_points_ < amount) {
		return false;
	}
	move_points_ -= amount;
	return true;
}

void Robot::AddAbility(std::shared_ptr<IAbility> ability) {
	abilities_.Add(std::move(ability));
}

bool Robot::HasAbility(AbilityType type) const {
	return abilities_.Has(type);
}

int Robot::GetAbilityCount() const {
	return abilities_.GetCount();
}

const IAbility& Robot::GetAbility(int slot) const {
	return abilities_.Get(slot);
}

bool Robot::IsAbilityTargeted(int slot) const {
	return abilities_.FindTargeted(slot) != nullptr;
}

std::optional<int> Robot::GetTargetedAbilityRange(int slot) const {
	const ITargetedAbility* ability = abilities_.FindTargeted(slot);
	if (ability == nullptr) {
		return std::nullopt;
	}
	return ability->GetRange();
}

void Robot::UpgradeAbility(int slot) {
	abilities_.Upgrade(slot);
}

AbilityUseResult Robot::CheckAbilityUsable(const IAbility& ability) {
	if (statuses_.Has(StatusType::kOverload)) {
		statuses_.Remove(StatusType::kOverload);
		return AbilityUseResult::kOverloaded;
	}
	if (energy_ < ability.GetEnergyCost()) {
		return AbilityUseResult::kNotEnoughEnergy;
	}
	return AbilityUseResult::kUsed;
}

template <typename UseFunction>
AbilityUseResult Robot::PerformAbility(const IAbility& ability, UseFunction use) {
	AbilityUseResult check = CheckAbilityUsable(ability);
	if (check != AbilityUseResult::kUsed) {
		return check;
	}
	if (!use()) {
		return AbilityUseResult::kInvalidTarget;
	}
	SpendEnergy(ability.GetEnergyCost());
	return AbilityUseResult::kUsed;
}

AbilityUseResult Robot::UseSelfAbility(GameWorld& world, int slot) {
	if (!abilities_.IsValidSlot(slot)) {
		return AbilityUseResult::kNoSuchAbility;
	}
	ISelfAbility* ability = abilities_.FindSelf(slot);
	if (ability == nullptr) {
		return AbilityUseResult::kWrongAbilityKind;
	}
	return PerformAbility(*ability, [&] { return ability->Use(world, *this); });
}

AbilityUseResult Robot::UseTargetedAbility(GameWorld& world, int slot, Position target_position) {
	if (!abilities_.IsValidSlot(slot)) {
		return AbilityUseResult::kNoSuchAbility;
	}
	ITargetedAbility* ability = abilities_.FindTargeted(slot);
	if (ability == nullptr) {
		return AbilityUseResult::kWrongAbilityKind;
	}
	return PerformAbility(*ability, [&] { return ability->Use(world, *this, target_position); });
}

void Robot::AddStatus(std::shared_ptr<IStatus> status) {
	statuses_.Add(std::move(status));
}

void Robot::UpdateStatuses() {
	statuses_.Tick(*this);
}

bool Robot::HasStatus(StatusType type) const {
	return statuses_.Has(type);
}

bool Robot::HasAnyStatus() const {
	return !statuses_.IsEmpty();
}

std::string Robot::GetStatusesString() const {
	return statuses_.GetNames();
}

bool Robot::HasPendingLevelUp() const {
	return pending_level_ups_ > 0;
}

void Robot::ConsumeLevelUp() {
	if (pending_level_ups_ > 0) {
		--pending_level_ups_;
	}
}

RobotData Robot::Describe() const {
	RobotData data;
	data.state.is_enemy = is_enemy_;
	data.state.stats = RobotStats{health_, max_health_, attack_, energy_, max_energy_,
								  exp_, exp_to_level_, speed_, sight_range_};
	data.state.rank = rank_;
	data.state.move_points = move_points_;
	data.state.pending_level_ups = pending_level_ups_;
	data.state.position = position_;
	data.abilities = abilities_.Describe();
	data.statuses = statuses_.Describe();
	return data;
}
