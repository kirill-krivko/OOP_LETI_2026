#ifndef CONSOLE_VIEW_H_
#define CONSOLE_VIEW_H_

#include <string>
#include <vector>

#include "field.h"
#include "fog_of_war.h"
#include "inventory.h"

class ConsoleView {
public:
	enum class Mode { kStandard, kEnemies, kWalls, kStatuses };

	ConsoleView();
	virtual ~ConsoleView();
	virtual bool UsesDefaults() const { return false; }


	ConsoleView(const ConsoleView&) = delete;
	ConsoleView& operator=(const ConsoleView&) = delete;

	void Draw(const Field& field, const FogOfWar& fog_of_war,
	          const Inventory& inventory, int turn, int level,
	          const std::string& hint);
	void DrawCursor(int x, int y);
	void ShowMenu(const std::string& title,
	              const std::vector<std::string>& options);
	void ShowMessage(const std::string& message);
	void NextMode();

protected:
	enum class Tile { kPlayer, kEnemy, kFactory, kWall, kFloor, kGrass, kSwamp, kStatus };
	virtual void GetTileStyle(Mode mode, Tile tile, std::string& symbol, short& color) const;
	bool InitCustomColor(short pair, short color);

private:
	static constexpr short kPlayerColor = 1;
	static constexpr short kEnemyColor = 2;
	static constexpr short kFactoryColor = 3;
	static constexpr short kWallColor = 4;
	static constexpr short kFloorColor = 5;
	static constexpr short kGrassColor = 6;
	static constexpr short kSwampColor = 7;
	static constexpr short kHintColor = 8;
	static constexpr short kEnemyHighlightColor = 9;
	static constexpr short kWallHighlightColor = 10;
	static constexpr short kStatusHighlightColor = 11;

	void InitColor(short pair, short color_256, short color_8,
	               short background = -1);
	void DrawTile(int x, int y, Tile tile, std::string symbol, short color,
	              bool bold = false);
	void DrawBorder(int width, int height);
	void DrawCell(const Field& field, const FogOfWar& fog_of_war, int x, int y);
	void DrawPlayerInfo(const Robot& player, int row);
	void DrawInventory(const Inventory& inventory, int row);
	std::string GetModeName() const;
	void PrintCell(int x, int y, const std::string& text, short color = 0,
	               bool bold = false);
	void Print(int row, int column, const std::string& text, short color = 0,
	           bool bold = false);

	Mode mode_ = Mode::kStandard;
	int message_row_ = 0;
};

#endif
