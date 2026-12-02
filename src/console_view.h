#ifndef CONSOLE_VIEW_H_
#define CONSOLE_VIEW_H_

#include <string>

#include "field.h"
#include "fog_of_war.h"

class ConsoleView {
public:
	ConsoleView();
	~ConsoleView();

	ConsoleView(const ConsoleView&) = delete;
	ConsoleView& operator=(const ConsoleView&) = delete;

	void Draw(const Field& field, const FogOfWar& fog_of_war, int turn);
	void ShowMessage(const std::string& message);
	int ReadKey();

private:
	static constexpr short kPlayerColor = 1;
	static constexpr short kEnemyColor = 2;
	static constexpr short kFactoryColor = 3;
	static constexpr short kWallColor = 4;
	static constexpr short kFloorColor = 5;
	static constexpr short kGrassColor = 6;
	static constexpr short kSwampColor = 7;
	static constexpr short kHintColor = 8;

	void InitColor(short pair, short color_256, short color_8);
	void DrawBorder(int width, int height);
	void PrintCell(int x, int y, const std::string& text, short color = 0,
	               bool bold = false);
	void Print(int row, int column, const std::string& text, short color = 0,
	           bool bold = false);

	int message_row_ = 0;
};

#endif
