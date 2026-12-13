#ifndef LONG_STRIKE_H_
#define LONG_STRIKE_H_

#include "targeted_ability.h"

class LongStrike : public TargetedAbility {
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
	static constexpr int kRange = 3;
	static constexpr int kEnergyCost = 10;
	static constexpr int kDamageUpgrade = 5;
	static constexpr int kBurningTurns = 2;

	int damage_ = 15;
};

#endif
