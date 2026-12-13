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

int Burning::EndTurn() {
	--turns_;
	return kDamagePerTurn;
}

bool Burning::IsExpired() const { return turns_ <= 0; }
