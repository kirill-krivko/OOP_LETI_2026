#ifndef AREA_STRIKE_H_
#define AREA_STRIKE_H_

#include "ability.h"

class AreaStrike : public Ability {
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
	static constexpr int kDamage = 12;
	static constexpr int kEnergyCost = 15;

	int radius_ = 1;
};

#endif
