#include <iostream>
#include <random>
#include <stdexcept>

#include "console_view.h"
#include "game.h"
#include "player_controller.h"

int main() {
	try {
		std::mt19937 random(std::random_device{}());
		ConsoleView view;
		PlayerController player_controller(view);
		Game game(view, player_controller, random);
		game.Run();
	} catch (const std::exception& error) {
		std::cerr << "Error: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
