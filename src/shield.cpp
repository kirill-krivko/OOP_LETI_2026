#include "shield.h"

#include <stdexcept>

Shield::Shield(int amount) : amount_(amount) {
	if (amount <= 0) {
		throw std::invalid_argument("shield amount must be positive");
	}
}

std::string Shield::GetName() const { return "Shield"; }

int Shield::GetValue() const { return amount_; }

std::shared_ptr<Status> Shield::Clone() const {
	return std::make_shared<Shield>(*this);
}

void Shield::Stack(const Status& other) { amount_ += other.GetValue(); }

bool Shield::BlocksMove() const { return false; }

bool Shield::TryBlockAbility() { return false; }

int Shield::AbsorbDamage(int damage) {
	if (damage <= amount_) {
		amount_ -= damage;
		return 0;
	}
	int rest = damage - amount_;
	amount_ = 0;
	return rest;
}

int Shield::GetAttackBonus() const { return 0; }

std::shared_ptr<Item> Shield::TakeItem() { return nullptr; }

int Shield::EndTurn() { return 0; }

bool Shield::IsExpired() const { return amount_ <= 0; }
