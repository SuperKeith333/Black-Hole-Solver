#include <print> 
#include <algorithm> 
#include <vector> 
#include <unordered_map> 
#include <memory> 
#include <omp.h> 
#include <chrono> 

const unsigned int INTERACTABLE[6] = { 3, 4, 5, 6, 7, 8 }; 
const unsigned int COL6[6] = { 5, 11, 17, 23, 29, 35 }; 
const unsigned int MAX_MOVES = 6; 
const unsigned int GRID[36] = { 
	0, 0, 0, 0, 0, 0,
		0, 0, 6, 0, 0, 0,
		0, 5, 2, 2, 1, 0,
		0, 0, 1, 2, 0, 0,
		0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 0
}; 
struct memory_grid { 
	unsigned int grid[36] = { 0 }; 
	std::unordered_map<int, std::vector<std::unique_ptr<memory_grid>>> possible_grids; 
	memory_grid* parent_grid = nullptr; 
	bool played = false; bool exhausted = false; 
};
void move_up(unsigned int* current_grid, unsigned int index); 
void move_down(unsigned int* current_grid, unsigned int index); 
void move_left(unsigned int* current_grid, unsigned int index); 
void move_right(unsigned int* current_grid, unsigned int index);
int generate_score(unsigned int* grid); 
int main() { 
	memory_grid root_grid = memory_grid(); 
	std::copy(std::begin(GRID), std::end(GRID), root_grid.grid); // Copy GRID to the root grid 
	memory_grid* current_grid = &root_grid; 

	unsigned int moves_played = 0; 
	auto start = std::chrono::high_resolution_clock::now(); 
	bool solved = false; 
	while (!solved) { 
		if (current_grid->possible_grids.empty()) { 
			#pragma omp parallel for schedule(dynamic) 
			for (int i = 0; i < 36; i++) { 
				if (std::find(INTERACTABLE, INTERACTABLE + (sizeof(INTERACTABLE) / sizeof(INTERACTABLE[0])), current_grid->grid[i]) != INTERACTABLE + (sizeof(INTERACTABLE) / sizeof(INTERACTABLE[0]))) { 
					// Check if value is in the interactable list 
					auto child_grid = std::make_unique<memory_grid>(); 
					std::copy(std::begin(current_grid->grid), std::end(current_grid->grid), child_grid->grid); 
					switch (current_grid->grid[i]) { 
						case 3: 
							child_grid->grid[i] = 0; 
							break; 
						case 4: 
							move_up(child_grid->grid, i); 
							break; 
						case 5: 
							move_right(child_grid->grid, i); 
							break; 
						case 6: 
							move_down(child_grid->grid, i); 
							break; 
						case 7: 
							move_left(child_grid->grid, i); 
							break;
						case 8: 
							child_grid->grid[i] = 1;
							break; 
					} 
					// Compute new grid score 
					
					int score = generate_score(child_grid->grid); // Safely add to the parent's possible_grids 
					#pragma omp critical 
					{ 
						auto raw_ptr = child_grid.get(); 
						raw_ptr->parent_grid = current_grid; 
						current_grid->possible_grids[score].push_back(std::move(child_grid)); 
					} 
				} 
			} 
		} 
		
		int lowest_score = current_grid->possible_grids.empty() ? -1 : current_grid->possible_grids.begin()->first; 

		if (lowest_score == 0) { 
			solved = true; 
		} else { 
			if (moves_played < MAX_MOVES) { 
				if (lowest_score == -1) { 
					if (current_grid->parent_grid != nullptr) { 
						current_grid->exhausted = true; 
						current_grid = current_grid->parent_grid; 
						moves_played -= 1; 
					} else { 
						std::print("Parent is NULL! Exiting"); 
						exit(-1); 
					} 
				} else { 
					bool selected_grid = false; 
					for (auto& [score, grids] : current_grid->possible_grids) { 
						auto it = std::find_if(grids.begin(), grids.end(), [](const auto& g) { 
							return !g->played && !g->exhausted; 
						}); 
						if (it != grids.end()) { 
							current_grid = it->get(); 
							current_grid->played = true; 
							moves_played++; 
							selected_grid = true; 
							break; 
						} 
					} 
					if (!selected_grid) { 
						current_grid->exhausted = true; 
						current_grid->possible_grids.clear(); 
						
						if (current_grid->parent_grid != nullptr) { 
							current_grid = current_grid->parent_grid; 
							moves_played -= 1; 
						} else { 
							std::print("Parent is NULL! Exiting"); 
							exit(-1); 
						} 
					} 
				} 
			} else { 
				current_grid->exhausted = true; 
				if (current_grid->parent_grid != nullptr) { 
					current_grid = current_grid->parent_grid; 
					moves_played -= 1; 
				} else { 
					std::print("Parent is NULL! Exiting"); 
					exit(-1); 
				} 
			} 
		} //for (int i = 0; i < 6; i++) { // for (int j = 0; j < 6; j++) { // std::print("{}", current_grid->grid[i * 6 + j]); // } // std::print("\n"); //} //std::print("{}\n", moves_played); //std::print("\n"); 
	} 
		
		auto end = std::chrono::high_resolution_clock::now(); 
		auto duration = duration_cast<std::chrono::milliseconds>(end - start); 
		std::print("Solved in {} ms ({:.2f} seconds)\n", duration.count(), duration.count() / 1000.0); 
		return 0; 
} 
	
int generate_score(unsigned int* grid) { 
	int score = 0; 
	
	for (int i = 0; i < 36; i++) { 
		if (grid[i] != 0 && grid[i] != 1) { 
			score += 1; 
		} 
	} 
	
	return score; 
} 

void move_up(unsigned int* current_grid, unsigned int index) { 
	if (index > 5) {
		unsigned int tiles_ahead_to_check = 1; 
		bool finished = false; 
		while (!finished) { 
			if (index - (6 * tiles_ahead_to_check) <= 35 && index - (6 * tiles_ahead_to_check) >= 0 && current_grid[index - (6 * tiles_ahead_to_check)] != 0 && current_grid[index - (6 * tiles_ahead_to_check)] != 1) { 
				tiles_ahead_to_check += 1; 
			} else if (index - (6 * tiles_ahead_to_check) <= 35 && index - (6 * tiles_ahead_to_check) >= 0) { 
				if (current_grid[index - (6 * tiles_ahead_to_check)] == 0) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						current_grid[index - (6 * i)] = current_grid[index - (6 * (i - 1))]; 
						current_grid[index - (6 * (i - 1))] = 0; 
					} 
					finished = true; 
				} else if (current_grid[index - (6 * tiles_ahead_to_check)] == 1) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						if (current_grid[index - (6 * i)] != 1) 
							current_grid[index - (6 * i)] = current_grid[index - (6 * (i - 1))]; 
						current_grid[index - (6 * (i - 1))] = 0; 
					} if (tiles_ahead_to_check == 1) 
						current_grid[index] = 0; 
					finished = true; 
				} 
			} else { 
				finished = true; 
			} 
		} 
	} 
} 
void move_down(unsigned int* current_grid, unsigned int index) { 
	if (index < 30) { 
		unsigned int tiles_ahead_to_check = 1; 
		bool finished = false; 
		while (!finished) { 
			if (index + (6 * tiles_ahead_to_check) <= 35 && index + (6 * tiles_ahead_to_check) >= 0 && current_grid[index + (6 * tiles_ahead_to_check)] != 0 && current_grid[index + (6 * tiles_ahead_to_check)] != 1) { 
				tiles_ahead_to_check += 1; 
			} else if (index + (6 * tiles_ahead_to_check) <= 35 && index + (6 * tiles_ahead_to_check) >= 0) { 
				if (current_grid[index + (6 * tiles_ahead_to_check)] == 0) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						current_grid[index + (6 * i)] = current_grid[index + (6 * (i - 1))]; 
						current_grid[index + (6 * (i - 1))] = 0; } 
					finished = true; 
				} else if (current_grid[index + (6 * tiles_ahead_to_check)] == 1) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						if (current_grid[index + (6 * i)] != 1)
							current_grid[index + (6 * i)] = current_grid[index + (6 * (i - 1))];
						current_grid[index + (6 * (i - 1))] = 0; 
					} 
					if (tiles_ahead_to_check == 1)
						current_grid[index] = 0; 
					finished = true; 
				} 
			} else { 
				finished = true; 
			} 
		} 
	} 
} 
void move_left(unsigned int* current_grid, unsigned int index) { 
	if (index != 0 && index != 6 && index != 12 && index != 18 && index != 24 && index != 30) { 
		unsigned int tiles_ahead_to_check = 1; 
		bool finished = false; 
		while (!finished) { 
			if (index - tiles_ahead_to_check <= 35 && index - tiles_ahead_to_check >= 0 && current_grid[index - tiles_ahead_to_check] != 0 && current_grid[index - tiles_ahead_to_check] != 1) { 
				tiles_ahead_to_check += 1; 
			} else if (index - tiles_ahead_to_check <= 35 && index - tiles_ahead_to_check >= 0) { 
				if (current_grid[index - tiles_ahead_to_check] == 0) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						current_grid[index - i] = current_grid[index - i + 1]; 
						current_grid[index - i + 1] = 0; 
					} 
					finished = true; 
				} else if (current_grid[index - tiles_ahead_to_check] == 1) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						if (current_grid[index - i] != 1) 
							current_grid[index - i] = current_grid[index - i + 1]; 
						current_grid[index - i + 1] = 0; 
					} 
					if (tiles_ahead_to_check == 1) 
						current_grid[index] = 0; 
					finished = true; 
				}
			} else { 
				finished = true; 
			} 
		} 
	} 
} 
void move_right(unsigned int* current_grid, unsigned int index) { 
	if (index != 5 && index != 11 && index != 17 && index != 23 && index != 29 && index != 35) { 
		unsigned int tiles_ahead_to_check = 1; 
		bool finished = false; 
		while (!finished) { 
			if (index + tiles_ahead_to_check <= 35 && index + tiles_ahead_to_check >= 0 && current_grid[index + tiles_ahead_to_check] != 0 && current_grid[index + tiles_ahead_to_check] != 1) { 
				tiles_ahead_to_check += 1; 
			} else if (index + tiles_ahead_to_check <= 35 && index + tiles_ahead_to_check >= 0) { 
				if (current_grid[index + tiles_ahead_to_check] == 0) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						current_grid[index + i] = current_grid[index + i - 1]; 
						current_grid[index + i - 1] = 0; 
					} 
					finished = true; 
				} else if (current_grid[index + tiles_ahead_to_check] == 1) { 
					for (int i = tiles_ahead_to_check; i > 0; i--) { 
						if (current_grid[index + i] != 1) 
							current_grid[index + i] = current_grid[index + i - 1]; 
						current_grid[index + i - 1] = 0; 
					} 
					if (tiles_ahead_to_check == 1) 
						current_grid[index] = 0; 
					finished = true; 
				} 
			} else { 
				finished = true; 
			} 
		} 
	} 
}