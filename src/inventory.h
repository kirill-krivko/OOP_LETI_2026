#ifndef INVENTORY_H_
#define INVENTORY_H_

#include <memory>
#include <vector>

#include "item.h"

class Inventory {
public:
	static constexpr int kCapacity = 5;

	bool Add(const Item& item);
	int GetCount() const;
	const Item& Get(int index) const;
	void Use(int index, Robot& robot);

private:
	void CheckIndex(int index) const;

	std::vector<std::shared_ptr<Item>> items_;
};

#endif
