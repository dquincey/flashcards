#include "draw.hpp"
#include "termbox2.h"
#include <algorithm>
#include <string_view>
#include <format>
#include <optional>
#include <print>
#include <string>
#include <iostream>
#include <cmath>

namespace draw {
void make_square(int x1, int y1, int x2, int y2, uintattr_t colour, std::optional<std::string> title)
{
    for (int i = 0; i < x2 - x1; i++) {
        tb_set_cell(i + x1, y1, 0x2500, colour | TB_BOLD, TB_DEFAULT);
        tb_set_cell(i + x1, y2, 0x2500, colour | TB_BOLD, TB_DEFAULT);
    }
    for (int i = 0; i < y2 - y1; i++) {
        tb_set_cell(x1, i + y1, 0x2502, colour | TB_BOLD, TB_DEFAULT);
        tb_set_cell(x2, i + y1, 0x2502, colour | TB_BOLD, TB_DEFAULT);
    }
    tb_set_cell(x1, y1, 0x256D, colour | TB_BOLD, TB_DEFAULT);
    tb_set_cell(x2, y1, 0x256E, colour | TB_BOLD, TB_DEFAULT);
    tb_set_cell(x1, y2, 0x2570, colour | TB_BOLD, TB_DEFAULT);
    tb_set_cell(x2, y2, 0x256f, colour | TB_BOLD, TB_DEFAULT);
    if (title.has_value()) {
        tb_print(x1 + 2, y1, colour, TB_DEFAULT, title.value().c_str());
    }
}
void display_flashcard(flashcard fl, bool revealed)
{
    int y1 = static_cast<int>(1 * (tb_height() - 1) / 3);
    int y2 = static_cast<int>(2 * (tb_height() - 1) / 3);
    int x1 = static_cast<int>(1 * (tb_width() - 1) / 5);
    int x2 = static_cast<int>(4 * (tb_width() - 1) / 5);
    int mid = static_cast<int>((tb_width() - 1) / 2);

    draw::make_square(x1, y1, mid - 1, y2);
    draw::make_square(mid + 1, y1, x2, y2);

    tb_print(x1 + 1, y1 + 1, TB_DEFAULT | TB_BOLD, TB_DEFAULT, fl.side_one.c_str());
    // print_paragraph(fl.side_one, x1 + 1, y1 + 1);
    if (revealed) {
        tb_print(std::floor(tb_width() / 2 + 1) + 1, y1 + 1, TB_DEFAULT | TB_BOLD, TB_DEFAULT, fl.side_two.c_str());
    }
}
void print_paragraph(const std::vector<std::string>& paragraph, int x, int y)
{
    int counter = 0;
    for (std::string i : paragraph) {
        tb_print(x, y + counter, TB_DEFAULT, TB_DEFAULT, i.c_str());
        counter++;
    }
}
} // namespace draw
