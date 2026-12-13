#include <string>
#include <iostream>
#include <cstdint>
#include <sstream>
#include <vector>
#include <variant>
#include <utility>
#include <stdexcept>
#include "../utils.hpp"

const std::string raw = utils::get_file_input("input.txt");
const std::vector<std::string> rows = utils::split(raw);

struct Point {        
    int x;
    int y;
};

struct Row {
    std::string op;
    std::variant<Point, std::string> from;
    std::variant<Point, std::string> to;
};

Row parse_row(std::string_view row) {
    const std::vector<std::string> parts = utils::split(row, ' ');

    if (row.find("at") != std::string::npos) {
        const auto [x, y] = utils::parse_coords(parts.back());
        return Row{"at", parts.at(0), Point{ x, y } };
    } else if (row.find("from") != std::string::npos) {
        const auto [offset_x, offset_y] = utils::parse_coords(parts.at(parts.size() - 3));
        return Row{ "from", parts.back(), Point{ offset_x, offset_y } };
    } else if (row.find("between") != std::string::npos) {
        return Row { "between", parts.at(parts.size() - 3), parts.back() };
    } else {
        throw std::invalid_argument("Unknown row: " + std::string(row));
    }
}

const std::pair<int, int> get_point_coords(std::string_view point) {
    const std::string prefix = std::string(point) + " ";
    
    auto it = std::find_if(rows.begin(), rows.end(), [&](const std::string& r) {
        return r.rfind(prefix, 0) == 0;
    });

    if (it == rows.end()) {
        throw std::invalid_argument("Unknown row for point: " + std::string(point));
    }

    const auto [op, from_point, to_point] = parse_row(*it);

    if (op == "at") {
        const auto& pt = std::get<Point>(to_point);
        return {pt.x, pt.y};    
    } else if (op == "from") {
        const auto&[offset_x, offset_y] = std::get<Point>(to_point);
        const auto&[x, y] = get_point_coords(std::get<std::string>(from_point));
        return { x + offset_x, y + offset_y };
    } else if (op == "between") {
        const auto [from_x, from_y] = get_point_coords(std::get<std::string>(from_point));
        const auto [to_x, to_y] = get_point_coords(std::get<std::string>(to_point));
        return { (from_x + to_x) / 2, (from_y + to_y) / 2 };
    }

    return {0, 0};
}

int main() {
    try {
        auto part1_res = get_point_coords("SHOVEL");

        std::cout << "Part 1: " << part1_res.first << ',' << part1_res.second << '\n';
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}