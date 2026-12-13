#ifndef STACKABLE_STATUS_H_
#define STACKABLE_STATUS_H_

class Status;

class StackableStatus {
public:
	virtual ~StackableStatus() = default;
	virtual void Stack(const Status& other) = 0;
};

#endif
