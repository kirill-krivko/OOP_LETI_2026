#ifndef ATTACK_BOOST_H_
#define ATTACK_BOOST_H_

#include "item.h"

class AttackBoost : public Item {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	void Use(Robot& robot) const override;
	std::shared_ptr<Item> Clone() const override;

private:
	static constexpr int kBonus = 10;
	static constexpr int kTurns = 3;
};

#endif
