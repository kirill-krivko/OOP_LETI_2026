#ifndef HEAL_H_
#define HEAL_H_

#include "ability.h"

class Heal : public Ability {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	int GetEnergyCost() const override;
	bool NeedsTarget() const override;
	int GetRange() const override;

	bool Use(Robot& user, Field& field, int target_x, int target_y) override;
	void Upgrade() override;
	std::shared_ptr<Ability> Clone() const override;

private:
	static constexpr int kEnergyCost = 15;
	static constexpr int kAmountUpgrade = 10;

	int amount_ = 20;
};

#endif
