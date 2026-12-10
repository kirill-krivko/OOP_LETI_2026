#include "teleport.h"

#include <algorithm>

#include "field.h"
#include "robot.h"

std::string Teleport::GetName() const { return "Teleport"; }

std::string Teleport::GetDescription() const {
	return "moves to a free cell at range " + std::to_string(kRange);
}

int Teleport::GetEnergyCost() const { return energy_cost_; }

bool Teleport::NeedsTarget() const { return true; }

int Teleport::GetRange() const { return kRange; }

bool Teleport::Use(Robot& user, Field& field, int target_x, int target_y) {
	if (!user.CanMove() || !user.IsInRange(target_x, target_y, kRange) ||
	    !field.IsFree(target_x, target_y)) {
		return false;
	}
	field.MoveRobot(user, target_x, target_y);
	return true;
}

void Teleport::Upgrade() {
	energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - kCostUpgrade);
}

std::shared_ptr<Ability> Teleport::Clone() const {
	return std::make_shared<Teleport>(*this);
}
