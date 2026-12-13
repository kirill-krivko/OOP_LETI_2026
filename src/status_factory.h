#ifndef STATUS_FACTORY_H_
#define STATUS_FACTORY_H_

#include <memory>
#include <random>

#include "item_factory.h"
#include "status.h"

class StatusFactory {
public:
	std::shared_ptr<Status> CreateRandom(std::mt19937& random) const;

	std::shared_ptr<Status> CreateEffect(std::mt19937& random) const;

private:
	static constexpr int kStatusKinds = 5;
	static constexpr int kSlowTurns = 1;
	static constexpr int kBurningTurns = 3;
	static constexpr int kShieldAmount = 10;

	ItemFactory item_factory_;
};

#endif
