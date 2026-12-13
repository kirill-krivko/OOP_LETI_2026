#ifndef EVENT_LOG_H_
#define EVENT_LOG_H_

#include <string>

class EventLog {
public:
	enum Level { kProgramInfo = 0, kGameInfo, kProgramError, kGameError, kCount };

	virtual ~EventLog() = default;
	void SetMask(unsigned mask) { mask_ = mask; }
	void Write(Level level, const std::string& message) const;

protected:
	virtual const char* Path(Level level) const = 0;

private:
	unsigned mask_ = 0;
};

#endif
