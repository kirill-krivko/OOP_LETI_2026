#ifndef ITEM_H_
#define ITEM_H_

#include <memory>
#include <string>

class Robot;

class Item {
public:
	virtual ~Item() = default;

	virtual std::string GetName() const = 0;
	virtual std::string GetDescription() const = 0;
	virtual void Use(Robot& robot) const = 0;
	virtual std::shared_ptr<Item> Clone() const = 0;
};

#endif
