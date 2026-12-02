#include "rage.h"

#include <stdexcept>

Rage::Rage(int turns, int bonus) : turns_(turns), bonus_(bonus) {
	if (turns <= 0 || bonus <= 0) {
		throw std::invalid_argument("rage turns and bonus must be positive");
	}
}

std::string Rage::GetName() const { return "Rage"; }

int Rage::GetValue() const { return turns_; }

std::shared_ptr<Status> Rage::Clone() const {
	return std::make_shared<Rage>(*this);
}

void Rage::Stack(const Status& other) { turns_ += other.GetValue(); }

bool Rage::BlocksMove() const { return false; }

bool Rage::TryBlockAbility() { return false; }

int Rage::AbsorbDamage(int damage) { return damage; }

int Rage::GetAttackBonus() const { return bonus_; }

std::shared_ptr<Item> Rage::TakeItem() { return nullptr; }

int Rage::EndTurn() {
	--turns_;
	return 0;
}

bool Rage::IsExpired() const { return turns_ <= 0; }
