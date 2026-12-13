#pragma once

#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <utility>
#include <string>
#include <algorithm>
#include <string_view>

namespace fs = std::filesystem;

namespace utils {
    inline const std::string get_file_input(
        std::string_view filename,
        std::string_view caller_file = __FILE__
    ) {
        const fs::path script_path = fs::weakly_canonical(fs::path(caller_file));
        const fs::path file_path = script_path.parent_path() / filename;

        std::ifstream file(file_path, std::ios::in);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + file_path.string());
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    #define get_file_input(filename) get_file_input((filename), __FILE__)

    inline std::vector<std::string> split(
        std::string_view raw,
        char delimiter = '\n'
    ) {
        std::vector<std::string> rows;
		rows.reserve(std::count(raw.begin(), raw.end(), delimiter) + 1);

        std::istringstream stream{std::string(raw)};
        std::string row;

        while (std::getline(stream, row, delimiter)) {
            if (delimiter == '\n' && !row.empty() && row.back() == '\r') {
                row.pop_back();
            }
            if (!row.empty()) {
                rows.push_back(row);
            }
        }

        return rows;
    }

    inline std::pair<int, int> parse_coords(std::string_view input) {
        std::istringstream iss{std::string(input)};
        
        int x = 0, y = 0;
        char comma = '\0';

        if (iss >> x >> comma >> y && comma == ',') {
            return {x, y};
        }

        throw std::invalid_argument("Failed to parse coords: " + std::string(input));
    }
}