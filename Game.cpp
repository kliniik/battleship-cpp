#include "Game.h"

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <string>
#include <filesystem>

Game::Game() : isPlayerTurn(true), playerBoard(10), enemyBoard(10) {
	srand(static_cast<unsigned int>(time(NULL)));
}

void Game::placeShipsRandomly(Board& board) {
	std::vector<int> shipLengths = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };

	for (int length : shipLengths) {
		bool placed = false;
		while (!placed) {
			int row = rand() % 10;
			int col = rand() % 10;
			bool horizontal = rand() % 2 == 0;

			if (board.placeShip(row, col, length, horizontal)) {
				placed = true;
			}
		}
	}
}

void Game::placeShipsManually() {
	std::vector<int> shipLengths = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
	for (int length : shipLengths) {
		bool placed = false;
		while (!placed) {
			int rowNumber;
			char colLetter, orientation;

			std::cout << "\nPlacing ship of length " << length << "." << std::endl;
			std::cout << "Enter starting cell (e.g. A 1) for the ship: ";
			std::cin >> colLetter >> rowNumber;

			std::cout << "Enter orientation (H for horizontal, V for vertical) for ship of length " << length << ": ";
			std::cin >> orientation;

			int c = toupper(colLetter) - 'A';
			int r = rowNumber - 1;
			bool horizontal = (toupper(orientation) == 'H');
			
			if (playerBoard.placeShip(r, c, length, horizontal)) {
				placed = true;
				playerBoard.printBoard();
			} else {
				std::cout << "Invalid placement. Ships cannot touch and must be within bounds." << std::endl;
			}
		}
	}
}

void Game::playerTurn() {
	char colLetter;
	int rowNumber;
	bool validShot = false;

	while(!validShot) {
		std::cout << "\nEnter cell number (e.g. B5) for your shot: ";
		if(!(std::cin >> colLetter >> rowNumber)) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid input. Please enter a letter (A-J) followed by a number (1-10)." << std::endl;
			continue;
		}

		int c = toupper(colLetter) - 'A';
		int r = rowNumber - 1;

		if(enemyBoard.canShoot(r, c)) {
			enemyBoard.takeShot(r, c);
			validShot = true;
		}
	}
}

void Game::enemyTurn() {
	std::cout << "\nEnemy's turn..." << std::endl;
	int row, col;
	bool validShot = false;

	// 
	while (!validShot) {
		if (!aiTargets.empty()) {
			auto target = aiTargets.back();
			aiTargets.pop_back();
			row = target.first;
			col = target.second;

			if(!playerBoard.isWithinBoard(row, col)) {
				continue; 
			}

			CellState state = playerBoard.getCellState(row, col);
			if (state != CellState::EMPTY && state != CellState::SHIP) {
				continue;
			}
		}
		// random search with checkersboard pattern logic for better efficiency
		else {
			int minAliveShipLength = playerBoard.getSmallestAliveShipLenght();

			row = rand() % 10;
			col = rand() % 10;

			if (minAliveShipLength > 1) {
				if ((row + col) % 2 != 0) {
					continue; 
				}
			}

			// check if cell is already shot at or excluded
			CellState state = playerBoard.getCellState(row, col);
			if(state != CellState::EMPTY && state != CellState::SHIP) {
				continue;
			}

			// check if the smallest ship can fit in the remaining space around this cell
			if (!playerBoard.canFitShip(row, col, minAliveShipLength)) {
				continue;
			}
		}

		std::cout << "Enemy fires at " << (char) ('A' + col) << (row + 1) << "..." << std::endl;
		playerBoard.takeShot(row, col);
		validShot = true;

		CellState result = playerBoard.getCellState(row, col);

		if(result == CellState::SUNK) {
			aiTargets.clear();
		}
		else if (result == CellState::HIT) {
			std::vector<std::pair<int, int>> newTargets = {
				{row - 1, col},
				{row + 1, col},
				{row, col - 1},
				{row, col + 1}
			};

			for(int i = 0; i < newTargets.size(); ++i) {
				int randomIndex = rand() % newTargets.size();
				std::swap(newTargets[i], newTargets[randomIndex]);
			}

			for(const auto& dir : newTargets) {
				aiTargets.push_back(dir);
			}
		}
	}
}

void Game::printRules() {
	system("cls");
	std::ifstream file("../../../rules.txt");

	if (!file) {
		std::cout << "Could not open rules file!" << std::endl;
		return;
	}
	else {
		std::string line;
		while (std::getline(file, line)) {
			std::cout << line << std::endl;
		}
		file.close();
	}

	std::cout << "\nPress Enter to continue to the game...";

	std::cin.clear();
	std::cin.ignore(1000, '\n');

	std::cin.get();
	system("cls");
}

void Game::start() {
	std::cout << "WELCOME TO BATTLESHIP!" << std::endl;
	std::cout << "You will be playing against the computer." << std::endl;

	char rules;
	std::cout << "\nDo you want to see the rules? (y/n) ";
	std::cin >> rules;

	if(rules == 'Y' || rules == 'y') {
		printRules();
	}

	char mode;
	std::cout << "Do you want to place your ships manually (m) or randomly (r)? ";
	std::cin >> mode;

	if (mode == 'M' || mode == 'm'){
		std::cout << "\nPlace your ships on a board." << std::endl;
		playerBoard.printBoard();
		placeShipsManually();
	}
	else {
		placeShipsRandomly(playerBoard);
	}
	placeShipsRandomly(enemyBoard);

	while(!playerBoard.allShipsSunk() && !enemyBoard.allShipsSunk()) {
		system("cls");

		std::cout << "Your Board:" << std::endl;
		playerBoard.printBoard();
		std::cout << "\nEnemy's Board:" << std::endl;
		enemyBoard.printBoard(false);

		std::map<int, int> enemyRemaining = enemyBoard.getRemainingShipCounts();
		std::cout << "\nEnemy fleet remaining:" << std::endl;
		std::cout << "\tBattleships (4): " << enemyRemaining[4] << std::endl;
		std::cout << "\tCruisers (3): " << enemyRemaining[3] << std::endl;
		std::cout << "\tDestroyers (2): " << enemyRemaining[2] << std::endl;
		std::cout << "\tSubmarines (1): " << enemyRemaining[1] << std::endl;

		if(isPlayerTurn) {
			playerTurn();
			if(enemyBoard.allShipsSunk()) {
				break;
			}
		}
		else {
			enemyTurn();
			if(playerBoard.allShipsSunk()) {
				break;
			}
		}

		isPlayerTurn = !isPlayerTurn;
		system("pause");
	}

	system("cls");
	std::cout << "Final Boards:" << std::endl;
	std::cout << "Your Board:" << std::endl;
	playerBoard.printBoard();
	std::cout << "\nEnemy's Board:" << std::endl;
	enemyBoard.printBoard(true);

	if (playerBoard.allShipsSunk()) {
		std::cout << "Game over! Enemy wins!" << std::endl;
	}
	else {
		std::cout << "Congratulations! You win!" << std::endl;
	}
}


