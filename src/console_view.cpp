#include "console_view.h"

#include <ncurses.h>

#include "robot.h"

ConsoleView::ConsoleView() {
	initscr();
	cbreak();
	noecho();
	curs_set(0);
	if (has_colors()) {
		start_color();
		use_default_colors();
		InitColor(kPlayerColor, 46, COLOR_GREEN);
		InitColor(kEnemyColor, 196, COLOR_RED);
		InitColor(kFactoryColor, 220, COLOR_YELLOW);
		InitColor(kWallColor, 33, COLOR_BLUE);
		InitColor(kFloorColor, 240, COLOR_WHITE);
		InitColor(kGrassColor, 107, COLOR_GREEN);
		InitColor(kSwampColor, 30, COLOR_CYAN);
		InitColor(kHintColor, 244, COLOR_WHITE);
		InitColor(kEnemyHighlightColor, 231, COLOR_WHITE, COLOR_RED);
		InitColor(kWallHighlightColor, 231, COLOR_WHITE, COLOR_BLUE);
		InitColor(kStatusHighlightColor, 16, COLOR_BLACK, COLOR_MAGENTA);
	}
}

ConsoleView::~ConsoleView() { endwin(); }

void ConsoleView::Draw(const Field& field, const FogOfWar& fog_of_war,
                       const Inventory& inventory, int turn, int level,
                       const std::string& hint) {
	erase();
	DrawBorder(field.GetWidth(), field.GetHeight());
	for (int y = 0; y < field.GetHeight(); ++y) {
		for (int x = 0; x < field.GetWidth(); ++x) {
			DrawCell(field, fog_of_war, x, y);
		}
	}

	int row = field.GetHeight() + 3;
	if (const Robot* player = field.GetPlayer()) {
		DrawPlayerInfo(*player, row);
	}
	Print(row + 1, 0,
	      "Level " + std::to_string(level) + "  Turn " + std::to_string(turn) + "  Enemies " +
	          std::to_string(field.GetEnemyCount()) + "  Factories " +
	          std::to_string(field.GetFactoryCount()) +
	          "  View: " + GetModeName());
	DrawInventory(inventory, row + 4);
	Print(row + 5, 0, hint, kHintColor);
	message_row_ = row + 7;
	refresh();
}

void ConsoleView::DrawCursor(int x, int y) {
	mvchgat(y + 1, (x + 1) * 2, 1, A_REVERSE, 0, nullptr);
	refresh();
}

void ConsoleView::ShowMenu(const std::string& title,
                           const std::vector<std::string>& options) {
	erase();
	Print(1, 2, title, kFactoryColor, true);
	int count = static_cast<int>(options.size());
	for (int i = 0; i < count; ++i) {
		Print(3 + i, 2, std::to_string(i + 1) + ". " + options[i]);
	}
	Print(4 + count, 2, count == 0 ? "Press any key" : "Press the number of an option",
	      kHintColor);
	refresh();
}

void ConsoleView::ShowMessage(const std::string& message) {
	Print(message_row_, 0, message, kFactoryColor, true);
	refresh();
}

void ConsoleView::NextMode() {
	switch (mode_) {
		case Mode::kStandard:
			mode_ = Mode::kEnemies;
			break;
		case Mode::kEnemies:
			mode_ = Mode::kWalls;
			break;
		case Mode::kWalls:
			mode_ = Mode::kStatuses;
			break;
		case Mode::kStatuses:
			mode_ = Mode::kStandard;
			break;
	}
}

void ConsoleView::InitColor(short pair, short color_256, short color_8,
                            short background) {
	init_pair(pair, COLORS >= 256 ? color_256 : color_8, background);
}

void ConsoleView::DrawBorder(int width, int height) {
	for (int x = 0; x <= width + 1; ++x) {
		Print(0, x * 2, "#");
		Print(height + 1, x * 2, "#");
	}
	for (int y = 1; y <= height; ++y) {
		Print(y, 0, "#");
		Print(y, (width + 1) * 2, "#");
	}
}

void ConsoleView::DrawCell(const Field& field, const FogOfWar& fog_of_war,
                           int x, int y) {
	short wall_color = mode_ == Mode::kWalls ? kWallHighlightColor : kWallColor;
	if (!fog_of_war.IsVisible(x, y)) {
		if (fog_of_war.IsKnownWall(x, y)) {
			DrawTile(x, y, Tile::kWall, "#",
			          mode_ == Mode::kWalls ? kWallHighlightColor : 0);
		} else if (fog_of_war.IsKnownFactory(x, y)) {
			DrawTile(x, y, Tile::kFactory, "F", kFactoryColor, true);
		}
		return;
	}

	const Robot* robot = field.GetRobotAt(x, y);
	if (field.GetFactoryAt(x, y) != nullptr) {
		DrawTile(x, y, Tile::kFactory, "F", kFactoryColor, true);
	} else if (robot != nullptr && !robot->IsEnemy()) {
		DrawTile(x, y, Tile::kPlayer, "@", kPlayerColor, true);
	} else if (robot != nullptr) {
		DrawTile(x, y, Tile::kEnemy, "E",
		          mode_ == Mode::kEnemies ? kEnemyHighlightColor : kEnemyColor,
		          true);
	} else if (!field.IsPassable(x, y)) {
		DrawTile(x, y, Tile::kWall, "#", wall_color);
	} else {
		Tile tile = Tile::kFloor;
		std::string symbol = ".";
		short color = kFloorColor;
		if (field.GetDifficulty(x, y) == Field::kSwamp) {
			tile = Tile::kSwamp;
			symbol = "~";
			color = kSwampColor;
		} else if (field.GetDifficulty(x, y) == Field::kGrass) {
			tile = Tile::kGrass;
			symbol = ",";
			color = kGrassColor;
		}
		if (mode_ == Mode::kStatuses && field.HasStatuses(x, y)) {
			tile = Tile::kStatus;
			color = kStatusHighlightColor;
		}
		DrawTile(x, y, tile, symbol, color);
	}
}

void ConsoleView::GetTileStyle(Mode, Tile, std::string&, short&) const {}

bool ConsoleView::InitCustomColor(short pair, short color) {
	return has_colors() && pair < COLOR_PAIRS && init_pair(pair, color, -1) != ERR;
}

void ConsoleView::DrawTile(int x, int y, Tile tile, std::string symbol, short color,
                           bool bold) {
	GetTileStyle(mode_, tile, symbol, color);
	PrintCell(x, y, symbol, color, bold);
}

void ConsoleView::DrawPlayerInfo(const Robot& player, int row) {
	Print(row, 0,
	      "HP " + std::to_string(player.GetHealth().GetCurrent()) + "/" +
	          std::to_string(player.GetHealth().GetMaximum()) + "  Energy " +
	          std::to_string(player.GetEnergy().GetCurrent()) + "/" +
	          std::to_string(player.GetEnergy().GetMaximum()) + "  Attack " +
	          std::to_string(player.GetAttack()) + "  Speed " +
	          std::to_string(player.GetSpeed()) + "  Rank " +
	          std::to_string(player.GetRank()) + " (" +
	          std::to_string(player.GetExperience()) + "/" +
	          std::to_string(player.GetExperienceToRankUp()) + ")");

	std::string abilities = "Abilities:";
	const AbilitySet& ability_set = player.GetAbilities();
	for (int i = 0; i < ability_set.GetCount(); ++i) {
		const Ability& ability = ability_set.Get(i);
		abilities += "  " + std::to_string(i + 1) + " " + ability.GetName() +
		             " (" + std::to_string(ability.GetEnergyCost()) + ")";
	}
	Print(row + 2, 0, abilities);

	std::string statuses = "Statuses:";
	const StatusSet& status_set = player.GetStatuses();
	if (status_set.GetCount() == 0) {
		statuses += " none";
	}
	for (int i = 0; i < status_set.GetCount(); ++i) {
		const Status& status = status_set.Get(i);
		statuses +=
		    "  " + status.GetName() + " " + std::to_string(status.GetValue());
	}
	Print(row + 3, 0, statuses);
}

void ConsoleView::DrawInventory(const Inventory& inventory, int row) {
	std::string items = "Items (" + std::to_string(inventory.GetCount()) + "/" +
	                    std::to_string(Inventory::kCapacity) + "):";
	for (int i = 0; i < inventory.GetCount(); ++i) {
		items += "  " + inventory.Get(i).GetName();
	}
	Print(row, 0, items);
}

std::string ConsoleView::GetModeName() const {
	switch (mode_) {
		case Mode::kEnemies:
			return "enemies";
		case Mode::kWalls:
			return "walls";
		case Mode::kStatuses:
			return "status cells";
		default:
			return "standard";
	}
}

void ConsoleView::PrintCell(int x, int y, const std::string& text, short color,
                            bool bold) {
	Print(y + 1, (x + 1) * 2, text, color, bold);
}

void ConsoleView::Print(int row, int column, const std::string& text,
                        short color, bool bold) {
	int attributes = COLOR_PAIR(color) | (bold ? A_BOLD : A_NORMAL);
	attron(attributes);
	mvaddstr(row, column, text.c_str());
	attroff(attributes);
}
