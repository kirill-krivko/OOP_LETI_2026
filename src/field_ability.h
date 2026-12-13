#ifndef FIELD_ABILITY_H_
#define FIELD_ABILITY_H_

#include "ability.h"

class Field;
class Robot;

class FieldAbility : public Ability {
public:
	virtual bool Use(Robot& user, Field& field) = 0;
};

#endif
