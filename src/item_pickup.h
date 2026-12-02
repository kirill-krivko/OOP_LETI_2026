#ifndef ITEM_PICKUP_H_
#define ITEM_PICKUP_H_

#include <vector>

#include "status.h"

class ItemPickup : public Status {
public:
	explicit ItemPickup(const Item& item);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	bool BlocksMove() const override;
	bool TryBlockAbility() override;
	int AbsorbDamage(int damage) override;
	int GetAttackBonus() const override;
	std::shared_ptr<Item> TakeItem() override;
	int EndTurn() override;
	bool IsExpired() const override;

private:
	std::vector<std::shared_ptr<Item>> items_;
	bool expired_ = false;
};

#endif
