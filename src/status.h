#ifndef STATUS_H_
#define STATUS_H_

#include <memory>
#include <string>

#include "item.h"

class Status {
public:
	virtual ~Status() = default;

	virtual std::string GetName() const = 0;
	virtual int GetValue() const = 0;
	virtual std::shared_ptr<Status> Clone() const = 0;
	virtual void Stack(const Status& other) = 0;

	virtual bool BlocksMove() const = 0;
	virtual bool TryBlockAbility() = 0;
	virtual int AbsorbDamage(int damage) = 0;
	virtual int GetAttackBonus() const = 0;
	virtual std::shared_ptr<Item> TakeItem() = 0;
	virtual int EndTurn() = 0;
	virtual bool IsExpired() const = 0;
};

#endif
