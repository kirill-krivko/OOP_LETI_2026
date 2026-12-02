#include "fog_of_war.h"

#include <stdexcept>

FogOfWar::FogOfWar(int width, int height)
    : width_(width),
      height_(height),
      visible_(height, std::vector<bool>(width, false)),
      known_walls_(height, std::vector<bool>(width, false)),
      known_factories_(height, std::vector<bool>(width, false)) {}

void FogOfWar::Update(const Field& field) {
	if (field.GetWidth() != width_ || field.GetHeight() != height_) {
		throw std::invalid_argument("field size does not match fog size");
	}
	visible_.assign(height_, std::vector<bool>(width_, false));

	const Robot* player = field.GetPlayer();
	if (player == nullptr) {
		return;
	}
	int player_x = field.GetX(*player);
	int player_y = field.GetY(*player);
	for (int y = 0; y < height_; ++y) {
		for (int x = 0; x < width_; ++x) {
			if (player->CanSee(x - player_x, y - player_y)) {
				visible_[y][x] = true;
				known_walls_[y][x] = !field.IsPassable(x, y);
				known_factories_[y][x] = field.GetFactoryAt(x, y) != nullptr;
			}
		}
	}
}

bool FogOfWar::IsVisible(int x, int y) const { return visible_[y][x]; }

bool FogOfWar::IsKnownWall(int x, int y) const { return known_walls_[y][x]; }

bool FogOfWar::IsKnownFactory(int x, int y) const {
	return known_factories_[y][x];
}
