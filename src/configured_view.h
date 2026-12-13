#ifndef CONFIGURED_VIEW_H_
#define CONFIGURED_VIEW_H_

#include <map>
#include <utility>

#include "console_view.h"

class ConfiguredView : public ConsoleView {
public:
	ConfiguredView();
	bool UsesDefaults() const override;

protected:
	void GetTileStyle(Mode mode, Tile tile, std::string& symbol,
	                  short& color) const override;

private:
	std::map<std::pair<Mode, Tile>, std::pair<char, short>> styles_;
};

#endif
