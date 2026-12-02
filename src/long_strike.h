#ifndef LONG_STRIKE_H_
#define LONG_STRIKE_H_

#include "ability.h"

class LongStrike : public Ability {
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
	static constexpr int kRange = 3;
	static constexpr int kEnergyCost = 10;
	static constexpr int kDamageUpgrade = 5;
	static constexpr int kBurningTurns = 2;

	int damage_ = 15;
};

#endif
