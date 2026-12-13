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

int Shield::AbsorbDamage(int damage) {
	if (damage <= amount_) {
		amount_ -= damage;
		return 0;
	}
	int rest = damage - amount_;
	amount_ = 0;
	return rest;
}

bool Shield::IsExpired() const { return amount_ <= 0; }
