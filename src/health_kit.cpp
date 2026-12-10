#include "health_kit.h"

#include "robot.h"

std::string HealthKit::GetName() const { return "Health kit"; }

std::string HealthKit::GetDescription() const {
	return "restores " + std::to_string(kHealth) + " HP";
}

void HealthKit::Use(Robot& robot) const { robot.Heal(kHealth); }

std::shared_ptr<Item> HealthKit::Clone() const {
	return std::make_shared<HealthKit>(*this);
}
