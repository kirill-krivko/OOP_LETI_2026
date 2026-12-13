#ifndef STATUS_H_
#define STATUS_H_

#include <memory>
#include <string>

class Status {
public:
	virtual ~Status() = default;

	virtual std::string GetName() const = 0;
	virtual int GetValue() const = 0;
	virtual std::shared_ptr<Status> Clone() const = 0;
	virtual bool IsExpired() const = 0;
};

#endif
