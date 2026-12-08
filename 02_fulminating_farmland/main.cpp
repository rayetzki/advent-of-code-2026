#include <iostream>
#include <string>
#include <cstdint>
#include <iterator>
#include <algorithm>
#include <map>

#include "../utils.hpp"

enum class Waypoints {
    RED,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET
};

static const std::map<char, Waypoints> waypoints{
    { 'r', Waypoints::RED },
    { 'o', Waypoints::ORANGE },
    { 'y', Waypoints::YELLOW },
    { 'g', Waypoints::GREEN },
    { 'b', Waypoints::BLUE },
    { 'v', Waypoints::VIOLET }
};

uint32_t calc_dist(const char a, const char b) {
    uint32_t start = static_cast<uint32_t>(waypoints.at(a));
    uint32_t end = static_cast<uint32_t>(waypoints.at(b));

    if (end > start) {
        return (end - start);
    }
    
    return (6 - start + end);
}
 
uint32_t part1(const std::string& content) {
    uint32_t total_dist = 0;
    char position = 'r';

    for (const auto& ch : content) {
        total_dist += calc_dist(position, ch);
        position = ch;
    }

    return total_dist;
}

uint32_t part2(const std::string& content) {
    std::map<char, uint32_t> counts;
    for (char c : content) {
        ++counts[c];
    }

    char current = 'r';
    uint32_t total_dist = 0;

    for (size_t step = 0; step < content.size(); ++step) {
        char best_char = '\0';
        uint32_t max_dist = 0;

        for (const auto& [candidate, count] : counts) {
            if (count <= 0) continue;
    
            const uint32_t dist = calc_dist(current, candidate);
            
            if (dist > max_dist) {
                max_dist = dist;
                best_char = candidate;
            }
        }

        total_dist += static_cast<uint32_t>(max_dist);
        --counts[best_char];
        current = best_char;
    }

    return total_dist;
}

int main() {    
    try {        
        std::string content = utils::get_file_input("input.txt");
        
        uint32_t part1_res = part1(content);
        uint32_t part2_res = part2(content);

        std::cout << "Part 1: " + std::to_string(part1_res) << '\n';
        std::cout << "Part 2: " + std::to_string(part2_res) << '\n';
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}