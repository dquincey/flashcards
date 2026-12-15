#include "writer.hpp"
#include <algorithm>
#include <format>
#include "draw.hpp"
#include "termbox2.h"
#include <iostream>
#include <fstream>
#include <vector>
namespace writer {
void write_flashcards(std::vector<flashcard> fl, std::string file_name)
{
    std::ofstream file(std::format("{}.txt", file_name));
    std::string final;
    for (flashcard i : fl) {
        final += std::format("\"{}\" \"{}\" \"{}\"\n", i.side_one, i.side_two, i.priority);
    }
    file << final;
    file.close();
}
std::vector<std::string> get_paragraph(std::string str)
{
    std::vector<std::string> paragraph;
    paragraph.reserve(std::count(str.begin(), str.end(), '\n') + 1);
    size_t start = 0;
    size_t pos = str.find('\n');
    while (pos != std::string::npos) {
        paragraph.emplace_back(str.substr(start, pos - start));
        start = pos + 1;
        pos = str.find('\n', start);
    }
    paragraph.emplace_back(str.substr(start));
    return paragraph;
}

void editor::render()
{
    int y1 = static_cast<int>(1 * (tb_height() - 1) / 5);
    int y2 = static_cast<int>(4 * (tb_height() - 1) / 5);
    int x1 = static_cast<int>(1 * (tb_width() - 1) / 9);
    int x2 = static_cast<int>(8 * (tb_width() - 1) / 9);
    int mid = static_cast<int>((tb_width() - 1) / 2);
    draw::make_square(x1, y1, mid - 1, y2);
    draw::make_square(mid + 1, y1, x2, y2);
    draw::print_paragraph(paragraph, x1 + 1, y1 + 1);
    tb_set_cursor(cursor_pos_x + x1 + 1, cursor_pos_y + y1 + 1);
}
editor::editor(std::string s)
    : paragraph(get_paragraph(s))
{
}
void editor::change_cursor(int x, int y)
{
    cursor_pos_x += x;
    cursor_pos_y += y;
    cursor_pos_y = std::clamp(cursor_pos_y, 0, static_cast<int>(paragraph.size() - 1));
    cursor_pos_x = std::clamp(cursor_pos_x, 0, static_cast<int>(paragraph[cursor_pos_y].size()));
}
void editor::backspace()
{
    if (cursor_pos_x - 1 < 0 and cursor_pos_y > 0) {
        cursor_pos_x = paragraph[cursor_pos_y - 1].size();
        paragraph[cursor_pos_y - 1] += paragraph[cursor_pos_y];
        paragraph.erase(paragraph.begin() + cursor_pos_y);
        change_cursor(0, -1);
    } else if (cursor_pos_x - 1 >= 0) {
        paragraph[cursor_pos_y].erase(paragraph[cursor_pos_y].begin() + cursor_pos_x - 1);
        change_cursor(-1, 0);
    }
}
void editor::newline()
{
    paragraph.insert(paragraph.begin() + cursor_pos_y + 1, paragraph[cursor_pos_y].substr(cursor_pos_x));
    paragraph[cursor_pos_y].erase(paragraph[cursor_pos_y].begin() + cursor_pos_x, paragraph[cursor_pos_y].end());
    change_cursor(0, 1);
    cursor_pos_x = 0;
}
void editor::insert_character(const char& c)
{
    paragraph[cursor_pos_y].insert(paragraph[cursor_pos_y].begin() + cursor_pos_x, c);
    change_cursor(1, 0);
}
}
