#include "ability_set.h"

#include <stdexcept>

AbilitySet::AbilitySet(const AbilitySet& other) {
	for (const auto& ability : other.abilities_) {
		abilities_.push_back(ability->Clone());
	}
}

AbilitySet& AbilitySet::operator=(const AbilitySet& other) {
	AbilitySet copy(other);
	abilities_.swap(copy.abilities_);
	return *this;
}

void AbilitySet::Add(const Ability& ability) {
	if (Find(ability.GetName()) != nullptr) {
		throw std::logic_error("robot already has this ability");
	}
	abilities_.push_back(ability.Clone());
}

Ability* AbilitySet::Find(const std::string& name) {
	for (auto& ability : abilities_) {
		if (ability->GetName() == name) {
			return ability.get();
		}
	}
	return nullptr;
}

int AbilitySet::GetCount() const { return static_cast<int>(abilities_.size()); }

Ability& AbilitySet::Get(int index) {
	CheckIndex(index);
	return *abilities_[index];
}

const Ability& AbilitySet::Get(int index) const {
	CheckIndex(index);
	return *abilities_[index];
}

void AbilitySet::CheckIndex(int index) const {
	if (index < 0 || index >= GetCount()) {
		throw std::out_of_range("ability index is out of range");
	}
}
