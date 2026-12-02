#include "long_strike.h"

#include "burning.h"
#include "field.h"
#include "robot.h"

std::string LongStrike::GetName() const { return "Long strike"; }

std::string LongStrike::GetDescription() const {
	return "damage " + std::to_string(damage_) + " at range " +
	       std::to_string(kRange) + ", sets on fire";
}

int LongStrike::GetEnergyCost() const { return kEnergyCost; }

bool LongStrike::NeedsTarget() const { return true; }

int LongStrike::GetRange() const { return kRange; }

bool LongStrike::Use(Robot& user, Field& field, int target_x, int target_y) {
	if (!user.IsInRange(target_x, target_y, kRange)) {
		return false;
	}
	Robot* target = field.GetRobotAt(target_x, target_y);
	if (target == nullptr || target == &user) {
		return false;
	}
	target->TakeDamage(damage_);
	target->AddStatus(Burning(kBurningTurns));
	return true;
}

void LongStrike::Upgrade() { damage_ += kDamageUpgrade; }

std::shared_ptr<Ability> LongStrike::Clone() const {
	return std::make_shared<LongStrike>(*this);
}
