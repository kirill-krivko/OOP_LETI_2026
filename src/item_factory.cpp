#include "item_factory.h"

#include "attack_boost.h"
#include "energy_cell.h"
#include "health_kit.h"

std::shared_ptr<Item> ItemFactory::CreateRandom(std::mt19937& random) const {
	std::uniform_int_distribution<int> kind(0, kItemKinds - 1);
	switch (kind(random)) {
		case 0:
			return std::make_shared<HealthKit>();
		case 1:
			return std::make_shared<EnergyCell>();
		default:
			return std::make_shared<AttackBoost>();
	}
}
