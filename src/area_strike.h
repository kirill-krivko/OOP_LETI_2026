#ifndef AREA_STRIKE_H_
#define AREA_STRIKE_H_

#include "field_ability.h"

class AreaStrike : public FieldAbility {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	int GetEnergyCost() const override;

	bool Use(Robot& user, Field& field) override;
	void Upgrade() override;
	std::shared_ptr<Ability> Clone() const override;

private:
	friend class SaveFile;
	static constexpr int kDamage = 12;
	static constexpr int kEnergyCost = 15;

	int radius_ = 1;
};

#endif
