#ifndef SLOW_H_
#define SLOW_H_

#include "status.h"

class Slow : public Status {
public:
	explicit Slow(int turns);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	bool BlocksMove() const override;
	bool TryBlockAbility() override;
	int AbsorbDamage(int damage) override;
	int GetAttackBonus() const override;
	std::shared_ptr<Item> TakeItem() override;
	int EndTurn() override;
	bool IsExpired() const override;

private:
	int turns_;
	bool just_applied_ = true;
};

#endif
