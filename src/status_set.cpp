#include "status_set.h"

#include <stdexcept>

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
			current->Stack(status);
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
		if (status->BlocksMove()) {
			return true;
		}
	}
	return false;
}

bool StatusSet::TryBlockAbility() {
	for (auto& status : statuses_) {
		if (status->TryBlockAbility()) {
			RemoveExpired();
			return true;
		}
	}
	return false;
}

int StatusSet::AbsorbDamage(int damage) {
	for (auto& status : statuses_) {
		damage = status->AbsorbDamage(damage);
	}
	RemoveExpired();
	return damage;
}

int StatusSet::GetAttackBonus() const {
	int bonus = 0;
	for (const auto& status : statuses_) {
		bonus += status->GetAttackBonus();
	}
	return bonus;
}

std::shared_ptr<Item> StatusSet::TakeItem() {
	for (auto& status : statuses_) {
		std::shared_ptr<Item> item = status->TakeItem();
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
		damage += status->EndTurn();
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
