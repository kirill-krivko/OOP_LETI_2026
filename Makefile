CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

game: src/*.cpp src/*.h
	$(CXX) $(CXXFLAGS) src/*.cpp -o game -lncurses

run: game
	./game

clean:
	rm -f game
