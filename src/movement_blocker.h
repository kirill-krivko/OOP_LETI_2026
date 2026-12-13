#ifndef MOVEMENT_BLOCKER_H_
#define MOVEMENT_BLOCKER_H_

class MovementBlocker {
public:
	virtual ~MovementBlocker() = default;
	virtual bool BlocksMove() const = 0;
};

#endif
