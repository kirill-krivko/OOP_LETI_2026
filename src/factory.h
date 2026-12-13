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

	int GetX() const;
	int GetY() const;
	void SetPosition(int x, int y);

private:
	friend class SaveFile;
	int production_period_;
	int turns_until_production_;
	BoundedValue health_;
	Robot product_;
	int x_ = 0;
	int y_ = 0;
};

#endif
