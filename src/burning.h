#ifndef BURNING_H_
#define BURNING_H_

#include "status.h"
#include "stackable_status.h"
#include "turn_effect.h"

class Burning : public Status, public StackableStatus, public TurnEffect {
public:
	static constexpr int kDamagePerTurn = 4;

	explicit Burning(int turns);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	int EndTurn() override;
	bool IsExpired() const override;

private:
	int turns_;
};

#endif
