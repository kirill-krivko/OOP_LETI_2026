#ifndef TELEPORT_H_
#define TELEPORT_H_

#include "ability.h"

class Teleport : public Ability {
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
	static constexpr int kRange = 5;
	static constexpr int kCostUpgrade = 5;
	static constexpr int kMinEnergyCost = 5;

	int energy_cost_ = 20;
};

#endif
