#include "Board.h"
#include <iostream>
#include "Ship.h"

Board::Board(int s) : size(s) {
	grid.resize(size, std::vector<CellState>( size, CellState::EMPTY));
}

bool Board::isWithinBoard(int row, int col) const {
	return row >= 0 && row < size && col >= 0 && col < size;
}

bool Board::canShoot(int row, int col) const {
	if(!isWithinBoard(row, col)) {
		std::cout << "Shot out of bounds!" << std::endl;
		return false;
	}

	if(grid[row][col] == CellState::HIT || grid[row][col] == CellState::MISS || grid[row][col] == CellState::SUNK) {
		std::cout << "Already shot at this location!" << std::endl;
		return false;
	}

	if(grid[row][col] == CellState::EXCLUDED) {
		std::cout << "This cell is excluded from shooting!" << std::endl;
		return false;
	}

	return (grid[row][col] == CellState::EMPTY || grid[row][col] == CellState::SHIP);
}

bool Board::allShipsSunk() const {
	if(ships.empty()) return false;

	for (const auto& ship : ships) {
		if (!ship.isSunk()) {
			return false;
		}
	}
	return true;
}

std::map<int, int> Board::getRemainingShipCounts() const {
	std::map<int, int> counts;

	counts[4] = 0;
	counts[3] = 0;
	counts[2] = 0;
	counts[1] = 0;

	for(const auto& ship : ships) {
		if(!ship.isSunk()) {
			counts[ship.getLength()]++;
		}
	}
	return counts;
}

bool Board::takeShot(int row, int col) {
	if(!canShoot(row, col)) {
		return false;
	}

	if (grid[row][col] == CellState::SHIP) {
		grid[row][col] = CellState::HIT;

		for(auto& ship : ships) {
			if(ship.checkHit(row, col)) {
				if(ship.isSunk()) {
					for(const auto& coord : ship.getCoordinates()) {
						grid[coord.first][coord.second] = CellState::SUNK;
					}

					for(const auto& coord : ship.getCoordinates()) {
						int r = coord.first;
						int c = coord.second;

						for(int nr = r - 1; nr <= r + 1; ++nr) {
							for(int nc = c - 1; nc <= c + 1; ++nc) {
								if(isWithinBoard(nr, nc)) {
									if(grid[nr][nc] == CellState::EMPTY) {
										grid[nr][nc] = CellState::EXCLUDED;
									}
								}
							}
						}
					}
					std::cout << "Ship sunk! Area around it is now excluded." << std::endl;
				}
				else {
					std::cout << "Hit!" << std::endl;
				}
				return true;
			}
		}
	}
	else {
		grid[row][col] = CellState::MISS;
		std::cout << "Miss!" << std::endl;
	}
	return false;
}

bool Board::placeShip(int startRow, int startCol, int length, bool horizontal) {
	std::vector<std::pair<int, int>> coordinates;
	
	for (int i=0; i<length; ++i) {
		int row = horizontal ? startRow : startRow + i;
		int col = horizontal ? startCol + i : startCol;

		if(!isWithinBoard(row, col)) {
			std::cout << "Ship placement out of bounds!" << std::endl;
			return false;
		}
		coordinates.push_back({row, col});
	}
	
	for(const auto& coords : coordinates) {
		int r = coords.first;
		int c = coords.second;

		for (int nr = r - 1; nr <= r + 1; ++nr) {
			for (int nc = c - 1; nc <= c + 1; ++nc) {
				if(isWithinBoard(nr, nc)) {
					if (grid[nr][nc] != CellState::EMPTY) {
						std::cout << "Ships cannot touch each other or overlap!" << std::endl;
						return false;
					}
				}
			}
		}
	}

	for (const auto& coords : coordinates) {
		grid[coords.first][coords.second] = CellState::SHIP;
	}

	ships.push_back(Ship(coordinates));
	return true;
}

CellState Board::getCellState(int row, int col) const {
	return grid[row][col];
}

int Board::getSmallestAliveShipLenght() const {
	int smallest = 5; // max ship length + 1
	for(const auto& ship : ships) {
		if(!ship.isSunk() && ship.getLength() < smallest) {
			smallest = ship.getLength();
		}
	}
	return smallest == 5 ? 1 : smallest;
}

bool Board::canFitShip(int row, int col, int lenght) const {
	// horizontal check
	int hSpace = 1;

	for(int i = col - 1; i >= 0; i--) {
		if (grid[row][i] == CellState::EMPTY || grid[row][i] == CellState::SHIP) {
			hSpace++;
		} else break;
	}

	for(int i = col + 1; i < size; ++i) {
		if(grid[row][i] == CellState::EMPTY || grid[row][i] == CellState::SHIP) {
			hSpace++;
		}
		else break;
	}

	if (hSpace >= lenght) {
		return true;
	}

	// vertical check
	int vSpace = 1;

	for(int i = row - 1; i >= 0; i--) {
		if (grid[i][col] == CellState::EMPTY || grid[i][col] == CellState::SHIP) {
			vSpace++;
		} else break;
	}

	for(int i = row + 1; i < size; ++i) {
		if(grid[i][col] == CellState::EMPTY || grid[i][col] == CellState::SHIP) {
			vSpace++;
		}
		else break;
	}

	return (vSpace >= lenght);
}

void Board::printBoard(bool showShips) const {
	std::cout << "   A B C D E F G H I J" << std::endl;

	for(int r = 0; r < size; ++r) {
		if(r + 1 < 10) std::cout << " ";
		std::cout << r + 1 << " ";

		//int rowNum = 0;
		for(int c = 0; c < size; ++c) {
			char displayChar;
			// Odnosimy siê do konkretnej komórki: wiersz r, kolumna c
			switch(grid[r][c]) {
			case CellState::EMPTY: displayChar = '.'; break;
			case CellState::SHIP:  displayChar = showShips ? 'S' : '.'; break;
			case CellState::HIT:   displayChar = 'x'; break;
			case CellState::MISS:  displayChar = 'O'; break;
			case CellState::SUNK:  displayChar = 'X'; break;
			case CellState::EXCLUDED: displayChar = '-'; break;
			//default:               displayChar = '?'; break;
			}
			std::cout << displayChar << " ";
		}
		std::cout << std::endl;
	}
}

