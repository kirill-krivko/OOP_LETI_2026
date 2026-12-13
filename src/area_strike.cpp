#include "area_strike.h"

#include <algorithm>

#include "field.h"
#include "overload.h"
#include "robot.h"

std::string AreaStrike::GetName() const { return "Area strike"; }

std::string AreaStrike::GetDescription() const {
	return "damage " + std::to_string(kDamage) + " in radius " +
	       std::to_string(radius_) + ", overloads";
}

int AreaStrike::GetEnergyCost() const { return kEnergyCost; }

bool AreaStrike::Use(Robot& user, Field& field) {
	bool hit = false;
	int min_y = std::max(0, user.GetY() - radius_);
	int max_y = std::min(field.GetHeight() - 1, user.GetY() + radius_);
	int min_x = std::max(0, user.GetX() - radius_);
	int max_x = std::min(field.GetWidth() - 1, user.GetX() + radius_);
	for (int y = min_y; y <= max_y; ++y) {
		for (int x = min_x; x <= max_x; ++x) {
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
