#include "overload.h"

std::string Overload::GetName() const { return "Overload"; }

int Overload::GetValue() const { return 1; }

std::shared_ptr<Status> Overload::Clone() const {
	return std::make_shared<Overload>(*this);
}

void Overload::Stack(const Status&) {}

bool Overload::BlocksMove() const { return false; }

bool Overload::TryBlockAbility() {
	expired_ = true;
	return true;
}

int Overload::AbsorbDamage(int damage) { return damage; }

int Overload::GetAttackBonus() const { return 0; }

std::shared_ptr<Item> Overload::TakeItem() { return nullptr; }

int Overload::EndTurn() { return 0; }

bool Overload::IsExpired() const { return expired_; }
