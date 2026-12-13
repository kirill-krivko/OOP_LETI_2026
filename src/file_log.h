#ifndef FILE_LOG_H_
#define FILE_LOG_H_

#include "event_log.h"

template <bool Split>
class FileLog : public EventLog {
protected:
	const char* Path(Level level) const override {
		if constexpr (Split) {
			return level >= kProgramError ? "errors.log" : "info.log";
		}
		return "game.log";
	}
};

#endif
