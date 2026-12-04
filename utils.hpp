#pragma once

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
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
}