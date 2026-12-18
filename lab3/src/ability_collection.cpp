#include "ability_collection.h"

#include <algorithm>
#include <stdexcept>

void AbilityCollection::Add(std::shared_ptr<IAbility> ability) {
	if (ability == nullptr) {
		throw std::invalid_argument("Способность не задана");
	}
	if (Has(ability->GetType())) {
		throw std::invalid_argument("У робота уже есть способность этого типа");
	}
	abilities_.push_back(std::move(ability));
}

bool AbilityCollection::Has(AbilityType type) const {
	return std::any_of(abilities_.begin(), abilities_.end(),
					   [type](const std::shared_ptr<IAbility>& ability) {
						   return ability->GetType() == type;
					   });
}

int AbilityCollection::GetCount() const {
	return static_cast<int>(abilities_.size());
}

bool AbilityCollection::IsValidSlot(int slot) const {
	return slot >= 0 && slot < GetCount();
}

const IAbility& AbilityCollection::Get(int slot) const {
	if (!IsValidSlot(slot)) {
		throw std::out_of_range("Неверный номер способности");
	}
	return *abilities_[slot];
}

void AbilityCollection::Upgrade(int slot) {
	if (!IsValidSlot(slot)) {
		throw std::out_of_range("Неверный номер способности");
	}
	abilities_[slot]->Upgrade();
}

ISelfAbility* AbilityCollection::FindSelf(int slot) const {
	return IsValidSlot(slot) ? dynamic_cast<ISelfAbility*>(abilities_[slot].get()) : nullptr;
}

ITargetedAbility* AbilityCollection::FindTargeted(int slot) const {
	return IsValidSlot(slot) ? dynamic_cast<ITargetedAbility*>(abilities_[slot].get()) : nullptr;
}

std::vector<AbilityData> AbilityCollection::Describe() const {
	std::vector<AbilityData> data;
	for (const auto& ability : abilities_) {
		data.push_back(AbilityData{ability->GetType(), ability->GetLevel()});
	}
	return data;
}
