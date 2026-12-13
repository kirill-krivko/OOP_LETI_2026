#include "configured_view.h"

#include <fstream>
#include <ncurses.h>

ConfiguredView::ConfiguredView() {
	const std::map<std::string, Mode> modes = {
		{"standard", Mode::kStandard}, {"enemies", Mode::kEnemies},
		{"walls", Mode::kWalls}, {"statuses", Mode::kStatuses}
	};
	const std::map<std::string, Tile> tiles = {
		{"player", Tile::kPlayer}, {"enemy", Tile::kEnemy},
		{"factory", Tile::kFactory}, {"wall", Tile::kWall},
		{"floor", Tile::kFloor}, {"grass", Tile::kGrass},
		{"swamp", Tile::kSwamp}, {"status", Tile::kStatus}
	};
	std::ifstream input("config/view.txt");
	decltype(styles_) loaded;
	std::string mode;
	std::string tile;
	std::string symbol;
	int color = 0;
	short pair = 12;
	while (input >> mode) {
		if (!(input >> tile >> symbol >> color) || !modes.count(mode) ||
		    !tiles.count(tile) || symbol.size() != 1 || symbol[0] < 33 ||
		    symbol[0] > 126 || color < 0 || color > 7) {
			return;
		}
		short selected = InitCustomColor(pair, static_cast<short>(color)) ? pair : 0;
		if (!loaded.emplace(std::make_pair(modes.at(mode), tiles.at(tile)),
		                     std::make_pair(symbol[0], selected)).second) {
			return;
		}
		++pair;
	}
	if (input.eof() && loaded.size() == modes.size() * tiles.size()) {
		styles_ = std::move(loaded);
	}
}

bool ConfiguredView::UsesDefaults() const { return styles_.empty(); }

void ConfiguredView::GetTileStyle(Mode mode, Tile tile, std::string& symbol,
                                  short& color) const {
	auto style = styles_.find({mode, tile});
	if (style != styles_.end()) {
		symbol.assign(1, style->second.first);
		color = style->second.second;
	}
}
