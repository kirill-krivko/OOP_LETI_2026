#include "bounded_value.h"

#include <algorithm>
#include <stdexcept>

BoundedValue::BoundedValue(int maximum) : current_(maximum), maximum_(maximum) {
	if (maximum <= 0) {
		throw std::invalid_argument("maximum must be positive");
	}
}

int BoundedValue::GetCurrent() const { return current_; }

int BoundedValue::GetMaximum() const { return maximum_; }

bool BoundedValue::IsEmpty() const { return current_ == 0; }

void BoundedValue::Increase(int amount) {
	CheckAmount(amount);
	current_ += std::min(maximum_ - current_, amount);
}

void BoundedValue::Decrease(int amount) {
	CheckAmount(amount);
	current_ = std::max(0, current_ - amount);
}

void BoundedValue::RaiseMaximum(int amount) {
	CheckAmount(amount);
	maximum_ += amount;
	current_ += amount;
}

void BoundedValue::CheckAmount(int amount) const {
	if (amount < 0) {
		throw std::invalid_argument("amount must be non-negative");
	}
}
