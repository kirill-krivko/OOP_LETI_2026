#ifndef ABILITY_H_
#define ABILITY_H_

#include <memory>
#include <string>

class Field;
class Robot;

class Ability {
public:
	virtual ~Ability() = default;

	virtual std::string GetName() const = 0;
	virtual std::string GetDescription() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual bool NeedsTarget() const = 0;
	virtual int GetRange() const = 0;

	virtual bool Use(Robot& user, Field& field, int target_x, int target_y) = 0;
	virtual void Upgrade() = 0;
	virtual std::shared_ptr<Ability> Clone() const = 0;
};

#endif
