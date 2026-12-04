#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <utility>
#include <unordered_map>

#include "../utils.hpp"

typedef std::pair<std::string, uint32_t> PairType;

std::unordered_map<std::string, uint32_t> count_lines(const std::string& content) {
    std::unordered_map<std::string, uint32_t> freq;
    std::size_t pos = 0;

    while (pos < content.size()) {
        const std::size_t end = content.find('\n', pos);
        const std::size_t len = (end == std::string::npos) ? (content.size() - pos) : (end - pos);

        std::string line = content.substr(pos, len);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        ++freq[line];

        if (end == std::string::npos) {
            break;
        }
        pos = end + 1;
    }

    return freq;
}

uint32_t part1(const std::string& content) {
    std::unordered_map<std::string, uint32_t> freq = count_lines(content);

    std::size_t count = std::min<size_t>(3, freq.size());

    std::vector<PairType> topThree(count);

    std::partial_sort_copy(
        freq.begin(), freq.end(),
        topThree.begin(), topThree.end(),
        [](const PairType& a, const PairType& b) {
            return a.second > b.second;
        });

    uint32_t mul = 1;

    for (const auto& el : topThree) {
        mul *= std::stoi(el.first); 
    }

    return mul;
}

uint32_t part2(const std::string& content) {
    std::unordered_map<std::string, uint32_t> freq = count_lines(content);

    std::size_t count = std::min<size_t>(3, freq.size());

    std::vector<PairType> bottomThree(count);

    std::partial_sort_copy(
        freq.begin(), freq.end(),
        bottomThree.begin(), bottomThree.end(),
        [](const PairType& a, const PairType& b) {
            return a.second < b.second;
        });

    uint32_t mul = 1;

    for (const auto& el : bottomThree) {
        mul *= std::stoi(el.first); 
    }

    return mul;
}

int main() {
    try {
        const std::string content = utils::get_file_input("input.txt");
        
        const uint32_t part1_res = part1(content);
        const uint32_t part2_res = part2(content);

        std::cout << "Part 1: " + std::to_string(part1_res) << std::endl;
        std::cout << "Part 2: " + std::to_string(part2_res) << std::endl;
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}