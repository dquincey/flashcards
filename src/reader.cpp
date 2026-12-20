#include "reader.hpp"
#include "flashcard.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <iostream>
#include <fstream>
#include "order.hpp"
#include <ostream>
#include <vector>
#include <print>
#include "draw.hpp"
#include <filesystem>
#include "files.hpp"
#include "termbox2.h"

namespace reader {

void read_file(std::filesystem::path file_path)
{
    order::flashcard_list.clear();
    for (int i = 0; i < 3; i++) {
        order::index_list[i].clear();
    }
    std::cerr << "reading: " << file_path << std::endl;
    std::ifstream file(file_path);
    std::string line;
    int current_index = 0;
    auto find_newlines = [](std::string& str) {
        for (size_t i = 0; i < str.size(); i++) {
            if (i > 0 and str[i - 1] == '\\' and str[i] == 'n') {
                str.replace(i - 1, 2, "\n");
            }
        }
    };
    std::array<int, 4> quote_positions;
    auto get_flashcard = [&](const std::string l) -> flashcard {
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
            return flashcard("", "", 2, current_index, file_path.stem());
        }
        return flashcard(side_one, side_two, 1, current_index, file_path.stem());
    };
    while (std::getline(file, line)) {
        flashcard fl = get_flashcard(line);
        order::flashcard_list.emplace_back(fl);
        order::index_list[fl.priority].emplace_back(fl.index);
        current_index++;
    }
    order::shuffle_cards();
}
}
