#ifndef ITEM_PROVIDER_H_
#define ITEM_PROVIDER_H_

#include <memory>

class Item;

class ItemProvider {
public:
	virtual ~ItemProvider() = default;
	virtual std::shared_ptr<Item> TakeItem() = 0;
};

#endif
