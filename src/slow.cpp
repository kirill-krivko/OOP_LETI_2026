#include "slow.h"

#include <stdexcept>

Slow::Slow(int turns) : turns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("slow turns must be positive");
	}
}

std::string Slow::GetName() const { return "Slow"; }

int Slow::GetValue() const { return turns_; }

std::shared_ptr<Status> Slow::Clone() const {
	return std::make_shared<Slow>(*this);
}

void Slow::Stack(const Status& other) { turns_ += other.GetValue(); }

bool Slow::BlocksMove() const { return true; }

int Slow::EndTurn() {
	if (just_applied_) {
		just_applied_ = false;
		return 0;
	}
	--turns_;
	return 0;
}

bool Slow::IsExpired() const { return turns_ <= 0; }
