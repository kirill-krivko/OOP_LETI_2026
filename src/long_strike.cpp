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

int LongStrike::GetRange() const { return kRange; }

bool LongStrike::Use(Robot& user, Field& field, AbilityTarget target) {
	if (!user.IsInRange(target.x, target.y, kRange)) {
		return false;
	}
	Robot* victim = field.GetRobotAt(target.x, target.y);
	if (victim == nullptr || victim == &user) {
		return false;
	}
	victim->TakeDamage(damage_);
	victim->AddStatus(Burning(kBurningTurns));
	return true;
}

void LongStrike::Upgrade() { damage_ += kDamageUpgrade; }

std::shared_ptr<Ability> LongStrike::Clone() const {
	return std::make_shared<LongStrike>(*this);
}
