#include "status_collection.h"

#include <algorithm>

#include "i_damage_absorber.h"
#include "i_mergeable_status.h"
#include "i_timed_status.h"

void StatusCollection::Add(std::shared_ptr<IStatus> status) {
	if (status == nullptr) {
		return;
	}
	for (auto& existing : statuses_) {
		if (existing->GetType() != status->GetType()) {
			continue;
		}
		if (auto* mergeable = dynamic_cast<IMergeableStatus*>(existing.get())) {
			mergeable->Merge(*status);
		}
		return;
	}
	statuses_.push_back(std::move(status));
}

void StatusCollection::Remove(StatusType type) {
	statuses_.erase(std::remove_if(statuses_.begin(), statuses_.end(),
								   [type](const std::shared_ptr<IStatus>& status) {
									   return status->GetType() == type;
								   }),
					statuses_.end());
}

bool StatusCollection::Has(StatusType type) const {
	return std::any_of(statuses_.begin(), statuses_.end(),
					   [type](const std::shared_ptr<IStatus>& status) {
						   return status->GetType() == type;
					   });
}

bool StatusCollection::IsEmpty() const {
	return statuses_.empty();
}

std::string StatusCollection::GetNames() const {
	std::string names;
	for (const auto& status : statuses_) {
		if (!names.empty()) {
			names += ", ";
		}
		names += status->GetName();
	}
	return names;
}

std::vector<StatusData> StatusCollection::Describe() const {
	std::vector<StatusData> data;
	for (const auto& status : statuses_) {
		data.push_back(status->Describe());
	}
	return data;
}

int StatusCollection::AbsorbDamage(int damage) {
	for (auto& status : statuses_) {
		if (auto* absorber = dynamic_cast<IDamageAbsorber*>(status.get())) {
			damage = absorber->AbsorbDamage(damage);
		}
	}
	RemoveFinished();
	return damage;
}

void StatusCollection::Tick(Robot& owner) {
	for (auto& status : statuses_) {
		if (auto* timed = dynamic_cast<ITimedStatus*>(status.get())) {
			timed->Tick(owner);
		}
	}
	RemoveFinished();
}

void StatusCollection::RemoveFinished() {
	statuses_.erase(
		std::remove_if(statuses_.begin(), statuses_.end(),
					   [](const std::shared_ptr<IStatus>& status) {
						   auto* timed = dynamic_cast<ITimedStatus*>(status.get());
						   auto* absorber = dynamic_cast<IDamageAbsorber*>(status.get());
						   return (timed != nullptr && timed->IsExpired()) ||
								  (absorber != nullptr && absorber->IsExhausted());
					   }),
		statuses_.end());
}
