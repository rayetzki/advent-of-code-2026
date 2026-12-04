#include <iostream>
#include "../utils.hpp"

int main() {
    try {
        const std::string_view content = utils::get_file_input("example.txt");
        std::cout << content << '\n';
    } catch (std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
    
    return 0;
}