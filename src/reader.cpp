#include "reader.hpp"
#include "flashcard.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <iostream>
#include <fstream>
#include "order.hpp"
#include <vector>
#include <print>
#include "draw.hpp"
#include "termbox2.h"

namespace reader {

std::vector<flashcard> read_file(std::string file_name)
{
    std::ifstream file(std::format("{}.txt", file_name));
    std::vector<flashcard> return_vector;
    std::string line;
    auto get_flashcard = [&](const std::string l) -> flashcard {
        std::array<int, 6> quote_positions;
        int current = 0;
        for (int i = 0; i < static_cast<int>(l.size()); i++) {
            if (l[i] == '\"') {
                quote_positions[current] = i;
                current++;
            }
        }
        std::string side_one = l.substr(quote_positions[0] + 1, quote_positions[1] - 1 - quote_positions[0]);
        std::string side_two = l.substr(quote_positions[2] + 1, quote_positions[3] - 1 - quote_positions[2]);
        int priority = std::stoi(l.substr(quote_positions[4] + 1, quote_positions[4] - 1 - quote_positions[5]));
        std::cerr << side_one << std::endl;

        std::cerr << side_two << std::endl;
        std::cerr << priority << std::endl;
        if (current < 6) {
            return flashcard("", "", 2);
        }
        return flashcard(side_one, side_two, priority);
    };
    while (std::getline(file, line)) {
        return_vector.push_back(get_flashcard(line));
    }
    return return_vector;
}
void sort_flashcards(std::string filename)
{
    for (flashcard i : read_file(filename)) {
        std::cerr << i.priority << std::endl;
        order::list[i.priority].emplace_back(i);
    }
}
}
