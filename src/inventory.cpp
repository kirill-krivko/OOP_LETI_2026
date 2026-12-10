#include "inventory.h"

#include <stdexcept>

bool Inventory::Add(const Item& item) {
	if (GetCount() >= kCapacity) {
		return false;
	}
	items_.push_back(item.Clone());
	return true;
}

int Inventory::GetCount() const { return static_cast<int>(items_.size()); }

const Item& Inventory::Get(int index) const {
	CheckIndex(index);
	return *items_[index];
}

void Inventory::Use(int index, Robot& robot) {
	CheckIndex(index);
	items_[index]->Use(robot);
	items_.erase(items_.begin() + index);
}

void Inventory::CheckIndex(int index) const {
	if (index < 0 || index >= GetCount()) {
		throw std::out_of_range("item index is out of range");
	}
}
