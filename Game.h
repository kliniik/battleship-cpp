#pragma once
#include <vector>
#include "Board.h"

class Game {
private:
	Board playerBoard;
	Board enemyBoard;
	bool isPlayerTurn;

	void playerTurn();
	void enemyTurn();

	void placeShipsManually();
	void placeShipsRandomly(Board& board);

	std::vector<std::pair<int, int>> aiTargets;

public:
	Game();
	void start();
	void printRules();
};
