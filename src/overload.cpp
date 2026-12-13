#include "overload.h"

std::string Overload::GetName() const { return "Overload"; }

int Overload::GetValue() const { return 1; }

std::shared_ptr<Status> Overload::Clone() const {
	return std::make_shared<Overload>(*this);
}

bool Overload::TryBlockAbility() {
	expired_ = true;
	return true;
}

bool Overload::IsExpired() const { return expired_; }
