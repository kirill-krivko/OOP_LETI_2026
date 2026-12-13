#include <exception>
#include <iostream>

#include "application.h"

int main() {
	try {
		Application application;
		application.Run();
	} catch (const std::exception& error) {
		std::cerr << "Error: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
