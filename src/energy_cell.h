#ifndef ENERGY_CELL_H_
#define ENERGY_CELL_H_

#include "item.h"

class EnergyCell : public Item {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	void Use(Robot& robot) const override;
	std::shared_ptr<Item> Clone() const override;

private:
	static constexpr int kEnergy = 25;
};

#endif
