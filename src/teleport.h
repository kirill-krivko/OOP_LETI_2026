#ifndef TELEPORT_H_
#define TELEPORT_H_

#include "targeted_ability.h"

class Teleport : public TargetedAbility {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	int GetEnergyCost() const override;
	int GetRange() const override;

	bool Use(Robot& user, Field& field, AbilityTarget target) override;
	void Upgrade() override;
	std::shared_ptr<Ability> Clone() const override;

private:
	friend class SaveFile;
	static constexpr int kRange = 5;
	static constexpr int kCostUpgrade = 5;
	static constexpr int kMinEnergyCost = 5;

	int energy_cost_ = 20;
};

#endif
