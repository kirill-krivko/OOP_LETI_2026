#ifndef STATUS_SET_H_
#define STATUS_SET_H_

#include <memory>
#include <vector>

#include "status.h"

class Item;

class StatusSet {
public:
	StatusSet() = default;
	StatusSet(const StatusSet& other);
	StatusSet& operator=(const StatusSet& other);
	StatusSet(StatusSet&& other) = default;
	StatusSet& operator=(StatusSet&& other) = default;
	~StatusSet() = default;

	void Add(const Status& status);
	int GetCount() const;
	const Status& Get(int index) const;

	bool BlocksMove() const;
	bool TryBlockAbility();
	int AbsorbDamage(int damage);
	int GetAttackBonus() const;
	std::shared_ptr<Item> TakeItem();
	int EndTurn();

private:
	void RemoveExpired();

	std::vector<std::shared_ptr<Status>> statuses_;
};

#endif
