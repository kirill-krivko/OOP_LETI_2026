#ifndef ITEM_FACTORY_H_
#define ITEM_FACTORY_H_

#include <memory>
#include <random>

#include "item.h"

class ItemFactory {
public:
	std::shared_ptr<Item> CreateRandom(std::mt19937& random) const;

private:
	static constexpr int kItemKinds = 3;
};

#endif
