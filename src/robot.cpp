#include "robot.h"

#include <algorithm>
#include <stdexcept>

#include "shield_status.h"

namespace {
const int kKillExp = 25;
const int kLevelUpHealthBonus = 10;
const int kLevelUpAttackBonus = 2;
const int kEnergyRestoreDivisor = 4;
}  // namespace

Robot::Robot(bool is_enemy, const RobotStats& stats)
	: health_(0),
	  max_health_(stats.max_health),
	  attack_(stats.attack),
	  energy_(0),
	  max_energy_(stats.max_energy),
	  exp_(stats.exp),
	  exp_to_level_(stats.exp_to_level),
	  speed_(stats.speed),
	  move_points_(stats.speed),
	  sight_range_(stats.sight_range),
	  is_enemy_(is_enemy),
	  pending_level_ups_(0) {
	if (max_health_ <= 0 || max_energy_ <= 0 || attack_ < 0 || speed_ < 0 ||
		sight_range_ < 0 || exp_ < 0 || exp_to_level_ <= 0 || exp_ >= exp_to_level_) {
		throw std::invalid_argument("Invalid robot stats");
	}
	SetHealth(stats.health);
	energy_ = std::max(0, std::min(stats.energy, max_energy_));
}

int Robot::GetHealth() const { return health_; }
int Robot::GetMaxHealth() const { return max_health_; }
int Robot::GetAttack() const { return attack_; }
int Robot::GetEnergy() const { return energy_; }
int Robot::GetMaxEnergy() const { return max_energy_; }
int Robot::GetExp() const { return exp_; }
int Robot::GetExpToLevel() const { return exp_to_level_; }
int Robot::GetSpeed() const { return speed_; }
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
	for (auto& status : statuses_) {
		damage = status->AbsorbDamage(damage);
	}
	RemoveExpiredStatuses();
	SetHealth(health_ - damage);
}

// Лечение сверх максимума здоровья превращается в щит на величину излишка.
void Robot::Heal(int amount) {
	if (amount <= 0 || !IsAlive()) {
		return;
	}
	int overflow = health_ + amount - max_health_;
	if (overflow > 0) {
		health_ = max_health_;
		AddStatus(std::make_unique<ShieldStatus>(overflow));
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

// Враг получает урон, союзник - лечение.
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

bool Robot::SpendEnergy(int amount) {
	if (amount < 0 || energy_ < amount) {
		return false;
	}
	energy_ -= amount;
	return true;
}

void Robot::AddExp(int amount) {
	if (amount <= 0) {
		return;
	}
	exp_ += amount;
	while (exp_ >= exp_to_level_) {
		LevelUp();
	}
}

void Robot::LevelUp() {
	exp_ -= exp_to_level_;
	max_health_ += kLevelUpHealthBonus;
	attack_ += kLevelUpAttackBonus;
	health_ = max_health_;
	++pending_level_ups_;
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

void Robot::AddAbility(std::unique_ptr<IAbility> ability) {
	if (ability != nullptr) {
		abilities_.push_back(std::move(ability));
	}
}

bool Robot::HasAbility(AbilityType type) const {
	for (const auto& ability : abilities_) {
		if (ability->GetType() == type) {
			return true;
		}
	}
	return false;
}

std::vector<IAbility*> Robot::GetAbilities() {
	std::vector<IAbility*> result;
	for (auto& ability : abilities_) {
		result.push_back(ability.get());
	}
	return result;
}

// Перегрузка блокирует способность и снимается при самой попытке её применить.
bool Robot::UseAbility(Game& game, int ability_index, Position target_position) {
	if (ability_index < 0 || ability_index >= static_cast<int>(abilities_.size())) {
		return false;
	}
	if (HasStatus(StatusType::kOverload)) {
		ClearStatus(StatusType::kOverload);
		return false;
	}
	IAbility& ability = *abilities_[ability_index];
	if (energy_ < ability.GetEnergyCost()) {
		return false;
	}
	if (!ability.Use(game, *this, target_position)) {
		return false;
	}
	SpendEnergy(ability.GetEnergyCost());
	return true;
}

// Одинаковые по типу статусы объединяются в один.
void Robot::AddStatus(std::unique_ptr<IStatus> status) {
	if (status == nullptr) {
		return;
	}
	for (auto& existing : statuses_) {
		if (existing->GetType() == status->GetType()) {
			existing->Merge(*status);
			return;
		}
	}
	statuses_.push_back(std::move(status));
}

void Robot::UpdateStatuses() {
	for (auto& status : statuses_) {
		status->Tick(*this);
	}
	RemoveExpiredStatuses();
}

bool Robot::HasStatus(StatusType type) const {
	for (const auto& status : statuses_) {
		if (status->GetType() == type) {
			return true;
		}
	}
	return false;
}

void Robot::ClearStatus(StatusType type) {
	statuses_.erase(
		std::remove_if(statuses_.begin(), statuses_.end(),
					   [type](const std::unique_ptr<IStatus>& status) {
						   return status->GetType() == type;
					   }),
		statuses_.end());
}

bool Robot::HasAnyStatus() const {
	return !statuses_.empty();
}

std::string Robot::GetStatusesString() const {
	std::string result;
	for (const auto& status : statuses_) {
		if (!result.empty()) {
			result += ", ";
		}
		result += status->GetName();
	}
	return result;
}

bool Robot::HasPendingLevelUp() const {
	return pending_level_ups_ > 0;
}

void Robot::ConsumeLevelUp() {
	if (pending_level_ups_ > 0) {
		--pending_level_ups_;
	}
}

void Robot::RemoveExpiredStatuses() {
	statuses_.erase(
		std::remove_if(statuses_.begin(), statuses_.end(),
					   [](const std::unique_ptr<IStatus>& status) {
						   return status->IsExpired();
					   }),
		statuses_.end());
}
