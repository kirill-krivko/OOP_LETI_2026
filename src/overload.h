#ifndef OVERLOAD_H_
#define OVERLOAD_H_

#include "status.h"
#include "ability_blocker.h"

class Overload : public Status, public AbilityBlocker {
public:
	std::string GetName() const override;
	int GetValue() const override;
	std::shared_ptr<Status> Clone() const override;
	bool TryBlockAbility() override;
	bool IsExpired() const override;

private:
	bool expired_ = false;
};

#endif
