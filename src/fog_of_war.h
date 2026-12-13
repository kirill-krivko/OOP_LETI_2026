#ifndef FOG_OF_WAR_H_
#define FOG_OF_WAR_H_

#include <vector>

#include "field.h"

class FogOfWar {
public:
	FogOfWar(int width, int height);

	void Update(const Field& field);

	bool IsVisible(int x, int y) const;
	bool IsKnownWall(int x, int y) const;
	bool IsKnownFactory(int x, int y) const;

private:
	friend class SaveFile;
	int width_;
	int height_;
	std::vector<std::vector<bool>> visible_;
	std::vector<std::vector<bool>> known_walls_;
	std::vector<std::vector<bool>> known_factories_;
};

#endif
