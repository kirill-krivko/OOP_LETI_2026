#include "heal.h"

#include "robot.h"
#include "shield.h"

std::string Heal::GetName() const { return "Heal"; }

std::string Heal::GetDescription() const {
	return "restores " + std::to_string(amount_) + " HP, extra goes to shield";
}

int Heal::GetEnergyCost() const { return kEnergyCost; }

bool Heal::NeedsTarget() const { return false; }

int Heal::GetRange() const { return 0; }

bool Heal::Use(Robot& user, Field&, int, int) {
	const BoundedValue& health = user.GetHealth();
	int extra = health.GetCurrent() + amount_ - health.GetMaximum();
	user.Heal(amount_);
	if (extra > 0) {
		user.AddStatus(Shield(extra));
	}
	return true;
}

void Heal::Upgrade() { amount_ += kAmountUpgrade; }

std::shared_ptr<Ability> Heal::Clone() const {
	return std::make_shared<Heal>(*this);
}
