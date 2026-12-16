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
    int current_index = 0;
    auto find_newlines = [](std::string& str) {
        for (size_t i = 0; i < str.size(); i++) {
            if (i > 0 and str[i - 1] == '\\' and str[i] == 'n') {
                str.replace(i - 1, 2, "\n");
            }
        }
    };
    auto get_flashcard = [&](const std::string l) -> flashcard {
        std::array<int, 4> quote_positions;
        int current = 0;
        for (int i = 0; i < static_cast<int>(l.size()); i++) {
            if (l[i] == '\"') {
                quote_positions[current] = i;
                current++;
                if (current > 3) {
                    break;
                }
            }
        }
        std::string side_one = l.substr(quote_positions[0] + 1, quote_positions[1] - 1 - quote_positions[0]);
        std::string side_two = l.substr(quote_positions[2] + 1, quote_positions[3] - 1 - quote_positions[2]);
        find_newlines(side_one);
        find_newlines(side_two);
        if (current < 4) {
            return flashcard("", "", 2, current_index, file_name);
        }
        return flashcard(side_one, side_two, 1, current_index, file_name);
    };

    while (std::getline(file, line)) {
        return_vector.emplace_back(get_flashcard(line));
        current_index++;
    }
    return return_vector;
}
void sort_flashcards(std::string filename)
{
    for (flashcard i : read_file(filename)) {
        order::list[i.priority].emplace_back(i);
    }
}
}
