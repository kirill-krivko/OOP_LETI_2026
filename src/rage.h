#ifndef RAGE_H_
#define RAGE_H_

#include "status.h"
#include "attack_bonus.h"
#include "stackable_status.h"
#include "turn_effect.h"

class Rage : public Status,
             public StackableStatus,
             public AttackBonus,
             public TurnEffect {
public:
	Rage(int turns, int bonus);

	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	void Stack(const Status& other) override;

	int GetAttackBonus() const override;
	int EndTurn() override;
	bool IsExpired() const override;

private:
	friend class SaveFile;
	int turns_;
	int bonus_;
};

#endif
