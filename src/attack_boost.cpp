#include "attack_boost.h"

#include "rage.h"
#include "robot.h"

std::string AttackBoost::GetName() const { return "Attack boost"; }

std::string AttackBoost::GetDescription() const {
	return "+" + std::to_string(kBonus) + " attack for " +
	       std::to_string(kTurns) + " turns";
}

void AttackBoost::Use(Robot& robot) const {
	robot.AddStatus(Rage(kTurns, kBonus));
}

std::shared_ptr<Item> AttackBoost::Clone() const {
	return std::make_shared<AttackBoost>(*this);
}
