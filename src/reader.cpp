#include "reader.hpp"
#include "flashcard.hpp"
#include <algorithm>
#include <array>
#include <format>
#include <fstream>
#include <vector>
#include <print>

namespace reader {
std::vector<flashcard> read_file(std::string file_name)
{
    std::ifstream file(std::format("{}.txt", file_name));
    std::vector<flashcard> return_vector;
    std::string line;
    auto get_flashcard = [&](const std::string l) -> flashcard {
        std::array<int, 4> quote_positions;
        int current = 0;
        for (int i = 0; i < static_cast<int>(l.size()); i++) {
            if (l[i] == '\"') {
                quote_positions[current] = i;
                current++;
            }
        }
        std::string side_one = l.substr(quote_positions[0] + 1, quote_positions[1] - 1 - quote_positions[0]);
        std::string side_two = l.substr(quote_positions[2] + 1, quote_positions[3] - 1 - quote_positions[2]);
        if (current < 4) {
            return flashcard("", "");
        }
        return flashcard(side_one, side_two);
    };
    while (std::getline(file, line)) {
        return_vector.push_back(get_flashcard(line));
    }
    return return_vector;
}
}
