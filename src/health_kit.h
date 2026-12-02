#ifndef HEALTH_KIT_H_
#define HEALTH_KIT_H_

#include "item.h"

class HealthKit : public Item {
public:
	std::string GetName() const override;
	std::string GetDescription() const override;
	void Use(Robot& robot) const override;
	std::shared_ptr<Item> Clone() const override;

private:
	static constexpr int kHealth = 30;
};

#endif
