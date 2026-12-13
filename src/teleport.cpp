#include "teleport.h"

#include <algorithm>

#include "field.h"
#include "robot.h"

std::string Teleport::GetName() const { return "Teleport"; }

std::string Teleport::GetDescription() const {
	return "moves to a free cell at range " + std::to_string(kRange);
}

int Teleport::GetEnergyCost() const { return energy_cost_; }

int Teleport::GetRange() const { return kRange; }

bool Teleport::Use(Robot& user, Field& field, AbilityTarget target) {
	if (!user.CanMove() || !user.IsInRange(target.x, target.y, kRange) ||
	    !field.IsFree(target.x, target.y)) {
		return false;
	}
	field.MoveRobot(user, target.x, target.y);
	return true;
}

void Teleport::Upgrade() {
	energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - kCostUpgrade);
}

std::shared_ptr<Ability> Teleport::Clone() const {
	return std::make_shared<Teleport>(*this);
}
