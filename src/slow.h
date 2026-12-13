#ifndef SLOW_H_
#define SLOW_H_

#include "status.h"
#include "movement_blocker.h"
#include "stackable_status.h"
#include "turn_effect.h"

class Slow : public Status,
             public StackableStatus,
             public MovementBlocker,
             public TurnEffect {
public:
	explicit Slow(int turns);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	bool BlocksMove() const override;
	int EndTurn() override;
	bool IsExpired() const override;

private:
	friend class SaveFile;
	int turns_;
	bool just_applied_ = true;
};

#endif
