#include <cstdint>
#include <string>
#include <iostream>
#include <vector>
#include <cctype>
#include <algorithm>
#include <cmath>
#include <unordered_set>

#include "../utils.hpp"

const std::string microvawe_do_operation(
	const std::string& value,
	const std::string& op,
	uint32_t MAX_VALUE = std::numeric_limits<uint32_t>::max()
) {
	const std::string initial_value = value;
	std::string new_value = initial_value;

	if (value.empty() || op.empty()) {
		return "0";
	}

	const auto arrow_pos = op.find("->");

	const uint32_t display_num = static_cast<uint32_t>(std::stoul(value));
	
	if (std::all_of(op.begin(), op.end(), [](unsigned char c) {
		return std::isdigit(c);
	})) {
		new_value = display_num == 0 ? op : new_value + op;
	} else if (op[0] == '*') {
		new_value = std::to_string(display_num * static_cast<uint32_t>(std::stoul(op.substr(1))));
	} else if (op[0] == '/') {
		if (op[1] == '0') throw std::invalid_argument("Cannot div by 0");
		const auto val = static_cast<uint32_t>(std::stoul(op.substr(1)));
		new_value = std::to_string(static_cast<uint32_t>(std::floor(display_num / val)));
	} else if (arrow_pos != std::string::npos) {
		const std::string from = op.substr(0, arrow_pos);
		const std::string to = op.substr(arrow_pos + 2);
		
		std::string result;
		result.reserve(new_value.size());
		std::size_t pos = 0;
		
		while (pos < new_value.size()) {
			const std::size_t found = new_value.find(from, pos);
			if (found == std::string_view::npos) {
				result.append(new_value.substr(pos));
				break;
			}
			result.append(new_value.substr(pos, found - pos));
			result.append(to);
			pos = found + from.size();
		}

		new_value = result;
	} else if (op == "oct") {		
		std::stringstream ss;
		ss << std::oct << display_num;
		new_value = ss.str();
	} else if (op == "bksp") {
		if (new_value.size() <= 1) {
			new_value = "0";
		} else {
			new_value.pop_back();
		}
	}

	const uint32_t uint32value = static_cast<uint32_t>(std::stoul(new_value));

	if (uint32value > MAX_VALUE) {
		new_value = std::to_string(std::stoul(initial_value));
	} else {
		new_value = std::to_string(uint32value);
	}

	return new_value;
}

uint32_t part1(const std::vector<std::string>& ops) {
	std::uint64_t total = 0;
    std::unordered_set<uint32_t> seen;

	std::vector<std::string> frontier{"0"};

    for (int step = 0; step < 3; ++step) {
        std::vector<std::string> next_frontier;

        for (const auto& current : frontier) {
            for (const auto& op : ops) {
                std::string next = microvawe_do_operation(current, op);
                uint32_t val = static_cast<uint32_t>(std::stoul(next));

                if (seen.insert(val).second) {
                    total += val;
                    next_frontier.push_back(std::move(next));
                }
            }
        }

        frontier = std::move(next_frontier);
    }

	return static_cast<uint32_t>(total);
}

uint64_t part2(const std::vector<std::string>& ops) {
	std::uint64_t total = 0;
    std::unordered_set<uint32_t> seen;
	std::vector<std::string> frontier{"0"};

    while (!frontier.empty()) {
        std::vector<std::string> next_frontier;

        for (const auto& current : frontier) {
            for (const auto& op : ops) {
                std::string next = microvawe_do_operation(current, op, 9999);
                uint32_t val = static_cast<uint32_t>(std::stoul(next));

                if (seen.insert(val).second) {
                    total += val;
                    next_frontier.push_back(std::move(next));
                }
            }
        }

        frontier = std::move(next_frontier);
    }

	return total;
}

int main() {
    try {
        const std::string raw = utils::get_file_input("input.txt");

		std::istringstream stream{raw};
		std::vector<std::string> words;
		words.reserve(std::count(raw.begin(), raw.end(), '\n') + 1);
		std::string word;

		while (std::getline(stream, word, ' ')) {
			words.push_back(word.substr(1, word.size() - 2));
		}
        
        const uint32_t part1_res = part1(words);
        const uint32_t part2_res = part2(words);

        std::cout << "Part 1: " + std::to_string(part1_res) << std::endl;
        std::cout << "Part 2: " + std::to_string(part2_res) << std::endl;
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}