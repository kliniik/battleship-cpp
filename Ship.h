#pragma once
#include <vector>

struct Ship {
private:
	std::vector<std::pair<int, int>> coordinates;
	int hits;
	int length;

public:
	Ship(std::vector<std::pair<int, int>> coords) 
		: coordinates(coords), hits(0), length(coords.size()) {}

	bool checkHit(int row, int col) {
		for (const auto& coord : coordinates) {
			if (coord.first == row && coord.second == col) {
				hits++;
				return true;
			}
		}
		return false;
	}
	
	bool isSunk() const {
		return hits >= length;
	}

	const std::vector<std::pair<int, int>>& getCoordinates() const {
		return coordinates;
	}

	int getLength() const {
		return length;
	}
};
