#ifndef BURNING_H_
#define BURNING_H_

#include "status.h"

class Burning : public Status {
public:
	static constexpr int kDamagePerTurn = 4;

	explicit Burning(int turns);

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
};

#endif
