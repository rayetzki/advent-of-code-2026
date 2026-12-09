#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <iostream>

#include "../utils.hpp"

uint32_t part1(const std::vector<std::string>& lines) {
	std::uint32_t total = 0;

	for (const auto& line : lines) {
		for (std::size_t len{1}; len <= line.size(); ++len) {
			bool has_sub = true;
	
			for (std::size_t i{0}; i < len; ++i) {
				std::size_t pos{i};
				
				char base_char = line[pos];

				while (pos < line.size()) {
					char test_char = line[pos];
					
					if (base_char == '?') {
						base_char = test_char;
					} else if (test_char != '?' && test_char != base_char) {
						has_sub = false;
						break;
					}

					pos += len;
				}
			}

			if (has_sub) {
				total += len;
				break;
			}
		}
	}

	return total;
}

uint32_t part2(const std::string& line) {
	std::uint32_t total = 0;

	for (std::size_t len{1}; len <= line.size(); ++len) {
		bool has_sub = true;

		for (std::size_t i{0}; i < len; ++i) {
			std::size_t pos{i};

			char base_char = line[pos];

			while (pos < line.size()) {
				char test_char = line[pos];
				
				if (base_char == '?') {
					base_char = test_char;
				} else if (test_char != '?' && test_char != base_char) {
					has_sub = false;
					break;
				}

				pos += len;
			}
		}

		if (has_sub) {
			total += len;
			break;
		}
	}

	return total;
}

int main() {
    try {
        std::string raw = utils::get_file_input("input.txt");

		std::vector<std::string> lines{};
		lines.reserve(std::count(raw.begin(), raw.end(), '\n') + 1);

		std::istringstream stream{raw};
        std::string line;

        while (std::getline(stream, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
		
        const uint32_t part1_res = part1(lines);

		raw.erase(
			std::remove_if(raw.begin(), raw.end(), [](const char c) {
				return c == '\n' || c == '\r';
			}),
			raw.end()
		);

        const uint32_t part2_res = part2(raw);

        std::cout << "Part 1: " + std::to_string(part1_res) << std::endl;
        std::cout << "Part 2: " + std::to_string(part2_res) << std::endl;
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}