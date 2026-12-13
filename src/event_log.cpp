#include "event_log.h"

#include <fstream>

void EventLog::Write(Level level, const std::string& message) const {
	if ((mask_ & (1u << level)) == 0) {
		return;
	}
	const char* labels[] = {"PROGRAM", "GAME", "PROGRAM ERROR", "GAME ERROR"};
	std::ofstream output(Path(level), std::ios::app);
	output << '[' << labels[level] << "] " << message << '\n';
}
