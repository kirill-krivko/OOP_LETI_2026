#include "burning.h"

#include <stdexcept>

Burning::Burning(int turns) : turns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("burning turns must be positive");
	}
}

std::string Burning::GetName() const { return "Burning"; }

int Burning::GetValue() const { return turns_; }

std::shared_ptr<Status> Burning::Clone() const {
	return std::make_shared<Burning>(*this);
}

void Burning::Stack(const Status& other) { turns_ += other.GetValue(); }

bool Burning::BlocksMove() const { return false; }

bool Burning::TryBlockAbility() { return false; }

int Burning::AbsorbDamage(int damage) { return damage; }

int Burning::GetAttackBonus() const { return 0; }

std::shared_ptr<Item> Burning::TakeItem() { return nullptr; }

int Burning::EndTurn() {
	--turns_;
	return kDamagePerTurn;
}

bool Burning::IsExpired() const { return turns_ <= 0; }
