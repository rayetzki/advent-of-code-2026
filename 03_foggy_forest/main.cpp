#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cstdint>

#include "../utils.hpp"

static const char BOX = '#';

uint32_t part1(const std::vector<std::string>& grid) {
	uint32_t count = 0;

	const std::size_t HEIGHT = grid.size();
	
	for (std::size_t r{0}; r < grid.size(); ++r) {
		const std::size_t WIDTH = grid[r].size();

		for (std::size_t c{0}; c < WIDTH; ++c) {
			if (grid[r][c] == BOX && (r < HEIGHT - 1) && (c < WIDTH - 1)) {
				const uint32_t max_size = std::min(HEIGHT - 1 - r, WIDTH - 1 - c);
	
				for (std::uint32_t size{1}; size <= max_size; ++size) {
					if (c + size >= WIDTH) {
						break;
					}
	
					if (
						grid[r][c + size] == BOX &&
						grid[r + size][c] == BOX && 
						grid[r + size][c + size] == BOX
					) {
						count++;
					}
				}
			}
		}
	}

    return count;
}

uint32_t part2(const std::vector<std::string>& grid) {
	uint32_t count = 0;

	const std::size_t HEIGHT = grid.size();
	
	for (std::size_t r{0}; r < grid.size(); ++r) {
		const std::size_t WIDTH = grid[r].size();

		for (std::size_t c{0}; c < WIDTH; ++c) {
			const uint32_t max_size = std::min(HEIGHT - 1 - r, WIDTH - 1 - c);

			for (std::uint32_t size{1}; size <= max_size; ++size) {
				for (std::uint32_t rot{0}; rot < size; ++rot) {
					if (
						grid[r][c + rot] == BOX &&
						grid[r + rot][c + size] == BOX &&
						grid[r + size - rot][c] == BOX && 
						grid[r + size][c + size - rot] == BOX
					) {
						count++;
					}
				}
			}
		}
	}

    return count;
}

int main() {    
    try {        
        std::string raw = utils::get_file_input("input.txt");

        std::vector<std::string> grid;
		grid.reserve(std::count(raw.begin(), raw.end(), '\n') + 1);

        std::istringstream stream{raw};
        std::string line;

        while (std::getline(stream, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty()) {
                grid.push_back(line);
            }
        }
            
        uint32_t part1_res = part1(grid);
	 	uint32_t part2_res = part2(grid);
		
        std::cout << "Part 1: " + std::to_string(part1_res) << '\n';
        std::cout << "Part 2: " + std::to_string(part2_res) << '\n';
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}