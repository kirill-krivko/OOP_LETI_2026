#ifndef TARGETED_ABILITY_H_
#define TARGETED_ABILITY_H_

#include "ability.h"
#include "ability_target.h"

class Field;
class Robot;

class TargetedAbility : public Ability {
public:
	virtual int GetRange() const = 0;
	virtual bool Use(Robot& user, Field& field, AbilityTarget target) = 0;
};

#endif
