#ifndef SELF_ABILITY_H_
#define SELF_ABILITY_H_

#include "ability.h"

class Robot;

class SelfAbility : public Ability {
public:
	virtual bool Use(Robot& user) = 0;
};

#endif
