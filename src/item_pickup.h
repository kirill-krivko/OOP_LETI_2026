#ifndef ITEM_PICKUP_H_
#define ITEM_PICKUP_H_

#include <vector>

#include "status.h"
#include "item_provider.h"
#include "stackable_status.h"
#include "turn_effect.h"

class ItemPickup : public Status,
                   public StackableStatus,
                   public ItemProvider,
                   public TurnEffect {
public:
	explicit ItemPickup(const Item& item);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	std::shared_ptr<Item> TakeItem() override;
	int EndTurn() override;
	bool IsExpired() const override;

private:
	friend class SaveFile;
	std::vector<std::shared_ptr<Item>> items_;
	bool expired_ = false;
};

#endif
