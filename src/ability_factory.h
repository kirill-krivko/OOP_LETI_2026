#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>
#include <random>

#include "ability.h"

class AbilityFactory {
public:
	int GetCount() const;
	std::shared_ptr<Ability> Create(int index) const;
	std::shared_ptr<Ability> CreateForEnemy(std::mt19937& random) const;

private:
	static constexpr int kAbilityKinds = 4;
};

#endif
