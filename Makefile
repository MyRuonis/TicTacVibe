CC=g++
CFLAGS=-std=c++17 -Wall -Wextra -O2

all: tictactoe

tictactoe: main.cpp tictactoe.cpp player.cpp
	$(CC) $(CFLAGS) -o tictactoe main.cpp tictactoe.cpp player.cpp

clean:
	rm -f tictactoe
