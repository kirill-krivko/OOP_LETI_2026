#ifndef ABILITY_H_
#define ABILITY_H_

#include <memory>
#include <string>

class Ability {
public:
	virtual ~Ability() = default;

	virtual std::string GetName() const = 0;
	virtual std::string GetDescription() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual void Upgrade() = 0;
	virtual std::shared_ptr<Ability> Clone() const = 0;
};

#endif
