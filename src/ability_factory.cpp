#include "ability_factory.h"

#include <stdexcept>

#include "area_strike.h"
#include "heal.h"
#include "long_strike.h"
#include "teleport.h"

int AbilityFactory::GetCount() const { return kAbilityKinds; }

std::shared_ptr<Ability> AbilityFactory::Create(int index) const {
	switch (index) {
		case 0:
			return std::make_shared<AreaStrike>();
		case 1:
			return std::make_shared<LongStrike>();
		case 2:
			return std::make_shared<Heal>();
		case 3:
			return std::make_shared<Teleport>();
		default:
			throw std::out_of_range("unknown ability index");
	}
}

std::shared_ptr<Ability> AbilityFactory::CreateForEnemy(
    std::mt19937& random) const {
	std::bernoulli_distribution heals(0.5);
	if (heals(random)) {
		return std::make_shared<Heal>();
	}
	return std::make_shared<Teleport>();
}
