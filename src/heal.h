#ifndef HEAL_H_
#define HEAL_H_

#include "self_ability.h"

class Heal : public SelfAbility {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	int GetEnergyCost() const override;

	bool Use(Robot& user) override;
	void Upgrade() override;
	std::shared_ptr<Ability> Clone() const override;

private:
	friend class SaveFile;
	static constexpr int kEnergyCost = 15;
	static constexpr int kAmountUpgrade = 10;

	int amount_ = 20;
};

#endif
