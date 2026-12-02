#include "area_strike.h"

#include "field.h"
#include "overload.h"
#include "robot.h"

std::string AreaStrike::GetName() const { return "Area strike"; }

std::string AreaStrike::GetDescription() const {
	return "damage " + std::to_string(kDamage) + " in radius " +
	       std::to_string(radius_) + ", overloads";
}

int AreaStrike::GetEnergyCost() const { return kEnergyCost; }

bool AreaStrike::NeedsTarget() const { return false; }

int AreaStrike::GetRange() const { return radius_; }

bool AreaStrike::Use(Robot& user, Field& field, int, int) {
	bool hit = false;
	for (int y = user.GetY() - radius_; y <= user.GetY() + radius_; ++y) {
		for (int x = user.GetX() - radius_; x <= user.GetX() + radius_; ++x) {
			Robot* other = field.GetRobotAt(x, y);
			if (other != nullptr && other != &user) {
				other->TakeDamage(kDamage);
				other->AddStatus(Overload());
				hit = true;
			}
		}
	}
	return hit;
}

void AreaStrike::Upgrade() { ++radius_; }

std::shared_ptr<Ability> AreaStrike::Clone() const {
	return std::make_shared<AreaStrike>(*this);
}
