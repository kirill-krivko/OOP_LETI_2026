#include "factory.h"

#include <stdexcept>

Factory::Factory(int production_period, int max_health, const Robot& product)
    : production_period_(production_period),
      turns_until_production_(production_period),
      health_(max_health),
      product_(product) {
	if (production_period <= 0) {
		throw std::invalid_argument("production period must be positive");
	}
	if (!product.IsEnemy()) {
		throw std::invalid_argument("factory can produce only enemies");
	}
}

bool Factory::IsDestroyed() const { return health_.IsEmpty(); }

void Factory::TakeDamage(int damage) { health_.Decrease(damage); }

bool Factory::Tick() {
	--turns_until_production_;
	if (turns_until_production_ > 0) {
		return false;
	}
	turns_until_production_ = production_period_;
	return true;
}

Robot Factory::Produce() const { return product_; }

int Factory::GetX() const { return x_; }

int Factory::GetY() const { return y_; }

void Factory::SetPosition(int x, int y) {
	x_ = x;
	y_ = y;
}
