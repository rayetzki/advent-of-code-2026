#include <iostream>
#include <string>
#include <cstdint>
#include <vector>
#include <sstream>
#include <fmt/format.h>

#include "../utils.hpp"

struct Instruction {
	std::int64_t value;
	char op;
	bool acc_first;
};

Instruction parse_line(const std::string_view line) {
	std::istringstream iss{std::string(line)};
	std::string first;
	iss >> first;

	if (first == "acc") {
		char op;
		std::int64_t value;
		iss >> op >> value;
		return { value, op, true };
	} else {
		std::string second;
		iss >> second;
		return { std::stoll(first), second[0], false };
	}
}

std::int64_t run_instruction(const std::string& row, std::int64_t acc) {
	std::size_t if_pos = row.find(" if ");

	if (if_pos != std::string::npos) {
		const std::string condition = row.substr(if_pos + 8);

		const char if_op = condition[0];
	
		auto if_num = std::stoll(condition.substr(2));

		if (
			(if_op == '<' && acc >= if_num) ||
			(if_op == '>' && acc <= if_num)
		) {
			return acc;
		}
	}

	const std::string operation = (if_pos != std::string::npos)
		? row.substr(6, if_pos - 6)
		: row.substr(6);

	const auto& [value, op, acc_first] = parse_line(operation);

	if (op == '-') {
		if (acc_first) {
			acc -= value;
		} else {
			acc = value - acc;
		}
	} else {
		acc += value;
	}

	return acc;	
}

std::int64_t part1(const std::vector<std::string>& rows) {
	std::int64_t acc{2026};

	for (const auto& row : rows) {
		acc = run_instruction(row, acc);
	}

	return acc;
}

int main() {
    try {
        const std::string raw = utils::get_file_input("input.txt");
        const std::vector<std::string> rows = utils::split(raw);

		auto part1_res = fmt::format("Part 1: {}", part1(rows));
		std::cout << part1_res << '\n';
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}