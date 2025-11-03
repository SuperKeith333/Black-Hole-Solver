#include <array>
#include <vector>
#include <iostream>
#include <queue>
#include <unordered_set>

const int MAX_MOVES = 10;

struct puzzle_state {
	std::array<uint8_t, 36> grid;
	unsigned int g = 0; // Moves Played
	unsigned int h = 0; // Tiles in Grid
	unsigned int f = 0; // g + h
	std::vector<int> path;
};

struct gridHash {
	std::size_t operator()(const std::array<uint8_t, 36> &grid) const {
		std::size_t h = 0;
		for (auto v : grid) {
			h = h * 31 + v;
		}
		return h;
	}
};

unsigned int getTilesRemaining(std::array<uint8_t, 36> grid);
void click_tile(std::array<uint8_t, 36> &array, unsigned int tilePosition);
void move_up(std::array<uint8_t, 36>& array, unsigned int index);
void move_down(std::array<uint8_t, 36>& array, unsigned int index);
void move_left(std::array<uint8_t, 36>& array, unsigned int index);
void move_right(std::array<uint8_t, 36>& array, unsigned int index);

int main() {
	puzzle_state startState;
	startState.grid = { 0, 0, 0, 0, 0, 0,
		0, 0, 0, 6, 0, 0,
		0, 1, 2, 5, 0, 0,
		0, 0, 0, 7, 2, 1,
		0, 0, 0, 4, 0, 0,
		0, 0, 0, 1, 0, 0 };
	startState.h = getTilesRemaining(startState.grid);
	startState.f = startState.g + startState.h;

	auto cmp = [](const puzzle_state& a, const puzzle_state& b) {return a.f > b.f; };
	std::priority_queue<puzzle_state, std::vector<puzzle_state>, decltype(cmp)> open(cmp);
	open.push(startState);

	std::unordered_set<std::array<uint8_t, 36>, gridHash> visited;

	while (!open.empty()) {
		puzzle_state current = open.top();
		open.pop();

		if (getTilesRemaining(current.grid) == 0) {
			std::cout << "Solution found in " << current.path.size() << " moves:\n";

			for (int tile_idx : current.path) {
				int row = tile_idx / 6;
				int col = tile_idx % 6;
				std::cout << "Click tile at (" << row << ", " << col << ")\n";
			}
			return 0;
		}

		if (visited.count(current.grid))
			continue;

		visited.insert(current.grid);

		for (int i = 0; i < 36; i++) {
			if (current.grid[i] != 0 && current.grid[i] != 1 && current.grid[i] != 2) {
				std::array<uint8_t, 36> newGrid = current.grid;
				click_tile(newGrid, i);

				puzzle_state newState;
				newState.grid = newGrid;
				newState.g = current.g + 1;
				newState.h = getTilesRemaining(newState.grid);
				newState.f = newState.g + newState.h;
				newState.path = current.path;
				newState.path.push_back(i);

				if (newState.g > MAX_MOVES)
					continue;
				if (!visited.count(newState.grid))
					open.push(newState);
			}
		}
	}
	std::cout << "UNSOLVEABLE" << std::endl;
	return 0;
}

void click_tile(std::array<uint8_t, 36>& array, unsigned int tilePosition) {
	unsigned int tile = array[tilePosition];

	switch (tile) {
	case 3:
		array[tilePosition] = 0;
		break;
	case 4:
		move_up(array, tilePosition);
		break;
	case 5:
		move_right(array, tilePosition);
		break;
	case 6:
		move_down(array, tilePosition);
		break;
	case 7:
		move_left(array, tilePosition);
		break;
	case 8:
		array[tilePosition] = 1;
		break;
	}
}

void move_up(std::array<uint8_t, 36>& array, unsigned int index) {
	if (index > 5) {
		unsigned int tiles_ahead_to_check = 1;
		bool finished = false;
		while (!finished) {
			if (index - (6 * tiles_ahead_to_check) <= 35 && index - (6 * tiles_ahead_to_check) >= 0 && array[index - (6 * tiles_ahead_to_check)] != 0 && array[index - (6 * tiles_ahead_to_check)] != 1) {
				tiles_ahead_to_check += 1;
			}
			else if (index - (6 * tiles_ahead_to_check) <= 35 && index - (6 * tiles_ahead_to_check) >= 0) {
				if (array[index - (6 * tiles_ahead_to_check)] == 0) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						array[index - (6 * i)] = array[index - (6 * (i - 1))];
						array[index - (6 * (i - 1))] = 0;
					}
					finished = true;
				}
				else if (array[index - (6 * tiles_ahead_to_check)] == 1) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						if (array[index - (6 * i)] != 1)
							array[index - (6 * i)] = array[index - (6 * (i - 1))];
						array[index - (6 * (i - 1))] = 0;
					} if (tiles_ahead_to_check == 1)
						array[index] = 0;
					finished = true;
				}
			}
			else {
				finished = true;
			}
		}
	}
}
void move_down(std::array<uint8_t, 36>& array, unsigned int index) {
	if (index < 30) {
		unsigned int tiles_ahead_to_check = 1;
		bool finished = false;
		while (!finished) {
			if (index + (6 * tiles_ahead_to_check) <= 35 && index + (6 * tiles_ahead_to_check) >= 0 && array[index + (6 * tiles_ahead_to_check)] != 0 && array[index + (6 * tiles_ahead_to_check)] != 1) {
				tiles_ahead_to_check += 1;
			}
			else if (index + (6 * tiles_ahead_to_check) <= 35 && index + (6 * tiles_ahead_to_check) >= 0) {
				if (array[index + (6 * tiles_ahead_to_check)] == 0) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						array[index + (6 * i)] = array[index + (6 * (i - 1))];
						array[index + (6 * (i - 1))] = 0;
					}
					finished = true;
				}
				else if (array[index + (6 * tiles_ahead_to_check)] == 1) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						if (array[index + (6 * i)] != 1)
							array[index + (6 * i)] = array[index + (6 * (i - 1))];
						array[index + (6 * (i - 1))] = 0;
					}
					if (tiles_ahead_to_check == 1)
						array[index] = 0;
					finished = true;
				}
			}
			else {
				finished = true;
			}
		}
	}
}
void move_left(std::array<uint8_t, 36>& array, unsigned int index) {
	if (index != 0 && index != 6 && index != 12 && index != 18 && index != 24 && index != 30) {
		unsigned int tiles_ahead_to_check = 1;
		bool finished = false;
		while (!finished) {
			if (index - tiles_ahead_to_check <= 35 && index - tiles_ahead_to_check >= 0 && array[index - tiles_ahead_to_check] != 0 && array[index - tiles_ahead_to_check] != 1) {
				tiles_ahead_to_check += 1;
			}
			else if (index - tiles_ahead_to_check <= 35 && index - tiles_ahead_to_check >= 0) {
				if (array[index - tiles_ahead_to_check] == 0) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						array[index - i] = array[index - i + 1];
						array[index - i + 1] = 0;
					}
					finished = true;
				}
				else if (array[index - tiles_ahead_to_check] == 1) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						if (array[index - i] != 1)
							array[index - i] = array[index - i + 1];
						array[index - i + 1] = 0;
					}
					if (tiles_ahead_to_check == 1)
						array[index] = 0;
					finished = true;
				}
			}
			else {
				finished = true;
			}
		}
	}
}
void move_right(std::array<uint8_t, 36>& array, unsigned int index) {
	if (index != 5 && index != 11 && index != 17 && index != 23 && index != 29 && index != 35) {
		unsigned int tiles_ahead_to_check = 1;
		bool finished = false;
		while (!finished) {
			if (index + tiles_ahead_to_check <= 35 && index + tiles_ahead_to_check >= 0 && array[index + tiles_ahead_to_check] != 0 && array[index + tiles_ahead_to_check] != 1) {
				tiles_ahead_to_check += 1;
			}
			else if (index + tiles_ahead_to_check <= 35 && index + tiles_ahead_to_check >= 0) {
				if (array[index + tiles_ahead_to_check] == 0) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						array[index + i] = array[index + i - 1];
						array[index + i - 1] = 0;
					}
					finished = true;
				}
				else if (array[index + tiles_ahead_to_check] == 1) {
					for (int i = tiles_ahead_to_check; i > 0; i--) {
						if (array[index + i] != 1)
							array[index + i] = array[index + i - 1];
						array[index + i - 1] = 0;
					}
					if (tiles_ahead_to_check == 1)
						array[index] = 0;
					finished = true;
				}
			}
			else {
				finished = true;
			}
		}
	}
}

unsigned int getTilesRemaining(std::array<uint8_t, 36> grid) {
	unsigned int tiles = 0;
	for (int val : grid) {
		if (val != 0 && val != 1) {
			tiles += 1;
		}
	}

	return tiles;
}