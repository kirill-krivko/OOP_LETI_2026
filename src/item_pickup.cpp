#include "item_pickup.h"

ItemPickup::ItemPickup(const Item& item) { items_.push_back(item.Clone()); }

std::string ItemPickup::GetName() const { return "Item pickup"; }

int ItemPickup::GetValue() const { return static_cast<int>(items_.size()); }

std::shared_ptr<Status> ItemPickup::Clone() const {
	return std::make_shared<ItemPickup>(*this);
}

void ItemPickup::Stack(const Status& other) {
	const auto* pickup = dynamic_cast<const ItemPickup*>(&other);
	if (pickup != nullptr) {
		items_.insert(items_.end(), pickup->items_.begin(),
		              pickup->items_.end());
	}
}

bool ItemPickup::BlocksMove() const { return false; }

bool ItemPickup::TryBlockAbility() { return false; }

int ItemPickup::AbsorbDamage(int damage) { return damage; }

int ItemPickup::GetAttackBonus() const { return 0; }

std::shared_ptr<Item> ItemPickup::TakeItem() {
	if (items_.empty()) {
		return nullptr;
	}
	std::shared_ptr<Item> item = items_.back();
	items_.pop_back();
	return item;
}

int ItemPickup::EndTurn() {
	expired_ = true;
	return 0;
}

bool ItemPickup::IsExpired() const { return expired_ || items_.empty(); }
