main: src/main.cpp
	g++ -Wall -std=c++11 src/main.cpp -lSDL2 -o main
run:
	./main