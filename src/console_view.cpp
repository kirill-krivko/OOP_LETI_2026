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
	}
}

ConsoleView::~ConsoleView() { endwin(); }

void ConsoleView::Draw(const Field& field, const FogOfWar& fog_of_war,
                       int turn) {
	erase();
	DrawBorder(field.GetWidth(), field.GetHeight());
	for (int y = 0; y < field.GetHeight(); ++y) {
		for (int x = 0; x < field.GetWidth(); ++x) {
			if (!fog_of_war.IsVisible(x, y)) {
				if (fog_of_war.IsKnownWall(x, y)) {
					PrintCell(x, y, "#");
				} else if (fog_of_war.IsKnownFactory(x, y)) {
					PrintCell(x, y, "F", kFactoryColor, true);
				}
				continue;
			}
			const Robot* robot = field.GetRobotAt(x, y);
			if (field.GetFactoryAt(x, y) != nullptr) {
				PrintCell(x, y, "F", kFactoryColor, true);
			} else if (robot != nullptr) {
				if (robot->GetTeam() == Robot::Team::kPlayer) {
					PrintCell(x, y, "@", kPlayerColor, true);
				} else {
					PrintCell(x, y, "E", kEnemyColor, true);
				}
			} else if (!field.IsPassable(x, y)) {
				PrintCell(x, y, "#", kWallColor);
			} else if (field.GetDifficulty(x, y) == Field::kSwamp) {
				PrintCell(x, y, "~", kSwampColor);
			} else if (field.GetDifficulty(x, y) == Field::kGrass) {
				PrintCell(x, y, ",", kGrassColor);
			} else {
				PrintCell(x, y, ".", kFloorColor);
			}
		}
	}

	int row = field.GetHeight() + 3;
	std::string turn_line = "Turn " + std::to_string(turn);
	if (const Robot* player = field.GetPlayer()) {
		Print(row, 0,
		      "HP " + std::to_string(player->GetHealth().GetCurrent()) + "/" +
		          std::to_string(player->GetHealth().GetMaximum()) +
		          "  Energy " +
		          std::to_string(player->GetEnergy().GetCurrent()) + "/" +
		          std::to_string(player->GetEnergy().GetMaximum()) +
		          "  Attack " + std::to_string(player->GetAttack()) +
		          "  Speed " + std::to_string(player->GetSpeed()) + "  Rank " +
		          std::to_string(player->GetRank()) + " (" +
		          std::to_string(player->GetExperience()) + "/" +
		          std::to_string(player->GetExperienceToRankUp()) + ")");
	}
	turn_line += "  Enemies " + std::to_string(field.GetEnemies().size()) +
	             "  Factories " + std::to_string(field.GetFactories().size());
	Print(row + 1, 0, turn_line);
	Print(row + 2, 0,
	      "wasd - dash, Shift+WASD - one step, Space - skip, Q - quit",
	      kHintColor);
	message_row_ = row + 4;
	refresh();
}

void ConsoleView::ShowMessage(const std::string& message) {
	Print(message_row_, 0, message, kFactoryColor, true);
	refresh();
}

int ConsoleView::ReadKey() { return getch(); }

void ConsoleView::InitColor(short pair, short color_256, short color_8) {
	init_pair(pair, COLORS >= 256 ? color_256 : color_8, -1);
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
