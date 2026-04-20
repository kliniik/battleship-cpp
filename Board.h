#pragma once
#include <vector>
#include <map>
#include "ship.h"

enum class CellState { EMPTY, SHIP, HIT, MISS, SUNK, EXCLUDED };

class Board {
private:
	int size;
	std::vector<std::vector<CellState>> grid;
	std::vector<Ship> ships;

public:
	Board(int s = 10);
	bool canShoot(int row, int col) const;
	bool takeShot(int row, int col);
	bool placeShip(int startRow, int startCol, int length, bool horizontal);
	CellState getCellState(int row, int col) const;
	void printBoard(bool showShips = true) const;
	bool allShipsSunk() const;
	bool isWithinBoard(int row, int col) const;
	std::map<int, int> getRemainingShipCounts() const;
	int getSmallestAliveShipLenght() const;
	bool canFitShip(int row, int col, int length) const;
};
