#include "status_set.h"

#include <stdexcept>

#include "ability_blocker.h"
#include "attack_bonus.h"
#include "damage_absorber.h"
#include "item_provider.h"
#include "movement_blocker.h"
#include "stackable_status.h"
#include "turn_effect.h"

StatusSet::StatusSet(const StatusSet& other) {
	for (const auto& status : other.statuses_) {
		statuses_.push_back(status->Clone());
	}
}

StatusSet& StatusSet::operator=(const StatusSet& other) {
	StatusSet copy(other);
	statuses_.swap(copy.statuses_);
	return *this;
}

void StatusSet::Add(const Status& status) {
	for (auto& current : statuses_) {
		if (current->GetName() == status.GetName()) {
			if (auto* stackable = dynamic_cast<StackableStatus*>(current.get())) {
				stackable->Stack(status);
			}
			return;
		}
	}
	statuses_.push_back(status.Clone());
}

int StatusSet::GetCount() const { return static_cast<int>(statuses_.size()); }

const Status& StatusSet::Get(int index) const {
	if (index < 0 || index >= GetCount()) {
		throw std::out_of_range("status index is out of range");
	}
	return *statuses_[index];
}

bool StatusSet::BlocksMove() const {
	for (const auto& status : statuses_) {
		const auto* blocker = dynamic_cast<const MovementBlocker*>(status.get());
		if (blocker != nullptr && blocker->BlocksMove()) {
			return true;
		}
	}
	return false;
}

bool StatusSet::TryBlockAbility() {
	for (auto& status : statuses_) {
		auto* blocker = dynamic_cast<AbilityBlocker*>(status.get());
		if (blocker != nullptr && blocker->TryBlockAbility()) {
			RemoveExpired();
			return true;
		}
	}
	return false;
}

int StatusSet::AbsorbDamage(int damage) {
	for (auto& status : statuses_) {
		if (auto* absorber = dynamic_cast<DamageAbsorber*>(status.get())) {
			damage = absorber->AbsorbDamage(damage);
		}
	}
	RemoveExpired();
	return damage;
}

int StatusSet::GetAttackBonus() const {
	int bonus = 0;
	for (const auto& status : statuses_) {
		if (const auto* effect = dynamic_cast<const AttackBonus*>(status.get())) {
			bonus += effect->GetAttackBonus();
		}
	}
	return bonus;
}

std::shared_ptr<Item> StatusSet::TakeItem() {
	for (auto& status : statuses_) {
		auto* provider = dynamic_cast<ItemProvider*>(status.get());
		if (provider == nullptr) {
			continue;
		}
		std::shared_ptr<Item> item = provider->TakeItem();
		if (item != nullptr) {
			RemoveExpired();
			return item;
		}
	}
	return nullptr;
}

int StatusSet::EndTurn() {
	int damage = 0;
	for (auto& status : statuses_) {
		if (auto* effect = dynamic_cast<TurnEffect*>(status.get())) {
			damage += effect->EndTurn();
		}
	}
	RemoveExpired();
	return damage;
}

void StatusSet::RemoveExpired() {
	for (auto it = statuses_.begin(); it != statuses_.end();) {
		if ((*it)->IsExpired()) {
			it = statuses_.erase(it);
		} else {
			++it;
		}
	}
}
