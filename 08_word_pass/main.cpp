#include <string>
#include <cstdint>
#include <algorithm>
#include <iostream>
#include <stdexcept>

#include "../utils.hpp"

std::string part1(
    std::string_view seed,
    const uint32_t start,
    const uint32_t len
) {
    const size_t stop_size{start + len};
    std::string password{seed};
    password.reserve(stop_size);

    std::size_t N{0};

    while (password.size() < stop_size) {
        const std::size_t prev_size{password.size()};
        password.append(std::string_view(password).substr(N, N + 1));
        std::reverse(password.begin() + prev_size, password.end());

        ++N;
    }

    password.erase(0, start - 1);
    password.resize(len);
    return password;
}

std::string part2(
    std::string_view seed,
    const long long start,
    const uint32_t len
) {
    std::string password;
    password.reserve(len);

    const auto seed_len = seed.size();

    for (std::size_t offset{0}; offset < len; ++offset) {
        const auto target_idx = (start - 1) + offset;

        if (target_idx < seed_len) {
            password.push_back(seed[target_idx]);
            continue;
        }

        std::uint64_t cur_len{seed_len};
        std::uint64_t N{0};

        while (true) {
            const auto chunk_len = std::min(N + 1, cur_len - N);
            if (cur_len + chunk_len > target_idx) {
                break;
            }
            cur_len += chunk_len;
            ++N;
        }

        std::uint64_t idx = target_idx;
    
        while (idx >= seed_len) {
            const std::uint64_t chunk_len = std::min(N + 1, cur_len - N);

            if (idx >= cur_len) {
                const std::uint64_t offset_in_chunk = idx - cur_len;
                idx = N + (chunk_len - 1) - offset_in_chunk;
            }
        
            if (N == 0) break;
        
            --N;
            cur_len -= std::min(N + 1, cur_len - N); // Note: only exact when N < cur_len - N
        }


        password.push_back(seed[idx]);
    }

    return password;
}

int main() {
    try {
        const std::string raw = utils::get_file_input("input.txt");
        const std::vector<std::string> rows = utils::split(raw);
        
        const std::string seed = rows[0].substr(rows[0].find(": ") + 2);
        const size_t start = std::stoull(rows[1].substr(rows[1].find(": ") + 2));
        const size_t len = std::stoull(rows[2].substr(rows[2].find(": ") + 2));

        auto part1_res = part1(seed, start, len);
        auto part2_res = part2(seed, 100000000000000 + start, len);

        std::cout << "Part 1: " << part1_res << '\n';
        std::cout << "Part 2: " << part2_res << '\n';
    } catch (std::exception& ex) {
        std::cerr << ex.what() << std::endl;
        std::cout << "Here" << std::endl;
        return 1;
    }
    
    return 0;
}