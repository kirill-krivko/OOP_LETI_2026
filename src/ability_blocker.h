#ifndef ABILITY_BLOCKER_H_
#define ABILITY_BLOCKER_H_

class AbilityBlocker {
public:
	virtual ~AbilityBlocker() = default;
	virtual bool TryBlockAbility() = 0;
};

#endif
