#include "status_factory.h"

#include "burning.h"
#include "item_pickup.h"
#include "overload.h"
#include "shield.h"
#include "slow.h"

std::shared_ptr<Status> StatusFactory::CreateRandom(
    std::mt19937& random) const {
	std::uniform_int_distribution<int> item(0, kStatusKinds - 1);
	if (item(random) == 0) {
		return std::make_shared<ItemPickup>(*item_factory_.CreateRandom(random));
	}
	return CreateEffect(random);
}

std::shared_ptr<Status> StatusFactory::CreateEffect(std::mt19937& random) const {
	std::uniform_int_distribution<int> kind(0, kStatusKinds - 2);
	switch (kind(random)) {
		case 0:
			return std::make_shared<Slow>(kSlowTurns);
		case 1:
			return std::make_shared<Overload>();
		case 2:
			return std::make_shared<Burning>(kBurningTurns);
		default:
			return std::make_shared<Shield>(kShieldAmount);
	}
}
