#ifndef FACTORY_H_
#define FACTORY_H_

#include "bounded_value.h"
#include "robot.h"

class Factory {
public:
	static constexpr int kSize = 2;

	Factory(int production_period, int max_health, const Robot& product);

	bool IsDestroyed() const;
	void TakeDamage(int damage);

	bool Tick();
	Robot Produce() const;

private:
	int production_period_;
	int turns_until_production_;
	BoundedValue health_;
	Robot product_;
};

#endif
