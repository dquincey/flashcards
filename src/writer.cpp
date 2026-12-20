#include "writer.hpp"
#include "order.hpp"
#include <algorithm>
#include <format>
#include "draw.hpp"
#include "reader.hpp"
#include "termbox2.h"
#include <iostream>
#include <fstream>
#include <vector>
#include "state.hpp"
#include <filesystem>
#include <cstdlib>
#include "files.hpp"

namespace writer {

void write_flashcards(std::vector<flashcard> fl, std::string file_name)
{
    file_name = (std::format("{}.txt", file_name));
    std::filesystem::path file_path = files::root / file_name;
    std::ofstream file(file_path);
    std::string final;
    for (flashcard i : fl) {
        final += std::format("\"{}\" \"{}\" \n", i.side_one, i.side_two);
    }
    file << final;
    file.close();
}

void write_flashcard(std::string s1, std::string s2, std::filesystem::path path)
{
    std::ofstream file(path, std::ios::app);
    file << std::format("\"{}\" \"{}\" \n", s1, s2);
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
std::string unparagraph(std::vector<std::string> paragraph)
{
    std::string final;
    for (std::string i : paragraph) {
        final += i + '\\' + 'n';
    }
    return final;
}

// All the editor functions

void editor::render()
{
    int y1 = static_cast<int>(1 * (tb_height() - 1) / 5);
    int y2 = static_cast<int>(4 * (tb_height() - 1) / 5);
    int x1 = static_cast<int>(1 * (tb_width() - 1) / 9);
    int x2 = static_cast<int>(8 * (tb_width() - 1) / 9);
    int mid = static_cast<int>((tb_width() - 1) / 2);
    draw::print_paragraph(paragraph_1, x1 + 1, y1 + 1);
    draw::print_paragraph(paragraph_2, mid + 2, y1 + 1);
    if (state::current_state == state::states::writing_one) {
        draw::make_square(x1, y1, mid - 1, y2, TB_YELLOW);
        draw::make_square(mid + 1, y1, x2, y2);
        tb_set_cursor(cursor_pos_x + x1 + 1, cursor_pos_y + y1 + 1);
    } else if (state::current_state == state::states::writing_two) {
        draw::make_square(x1, y1, mid - 1, y2);
        draw::make_square(mid + 1, y1, x2, y2, TB_YELLOW);
        tb_set_cursor(cursor_pos_x + mid + 2, cursor_pos_y + y1 + 1);
    }
}
editor::editor(std::string s1, std::string s2)
    : paragraph_1(get_paragraph(s1))
    , paragraph_2(get_paragraph(s2))
{
    cursor_pos_y = current_paragraph().size() - 1;
    cursor_pos_x = current_paragraph().back().size();
    last_cursor_pos_x = other_paragraph().back().size();
    last_cursor_pos_y = other_paragraph().size() - 1;
}

editor::editor()
{
    clear();
}

void editor::clear()
{
    paragraph_2.clear();
    paragraph_1.clear();
    cursor_pos_y = 0;
    cursor_pos_x = 0;
    last_cursor_pos_x = 0;
    last_cursor_pos_y = 0;
    paragraph_1.emplace_back("");
    paragraph_2.emplace_back("");
}
std::vector<std::string>& editor::current_paragraph()
{
    if (state::current_state == state::states::writing_two) {
        return paragraph_2;
    } else {
        return paragraph_1;
    }
}

std::vector<std::string>& editor::other_paragraph()
{
    if (state::current_state == state::states::writing_two) {
        return paragraph_1;
    } else {
        return paragraph_2;
    }
}
void editor::change_cursor(int x, int y)
{
    cursor_pos_x += x;
    cursor_pos_y += y;
    cursor_pos_y = std::clamp(cursor_pos_y, 0, static_cast<int>(current_paragraph().size() - 1));
    cursor_pos_x = std::clamp(cursor_pos_x, 0, static_cast<int>(current_paragraph()[cursor_pos_y].size()));
}

void editor::backspace()
{
    if (cursor_pos_x - 1 < 0 and cursor_pos_y > 0) {
        cursor_pos_x = current_paragraph()[cursor_pos_y - 1].size();
        current_paragraph()[cursor_pos_y - 1] += current_paragraph()[cursor_pos_y];
        current_paragraph().erase(current_paragraph().begin() + cursor_pos_y);
        change_cursor(0, -1);
    } else if (cursor_pos_x - 1 >= 0) {
        current_paragraph()[cursor_pos_y].erase(current_paragraph()[cursor_pos_y].begin() + cursor_pos_x - 1);
        change_cursor(-1, 0);
    }
}

void editor::newline()
{
    current_paragraph().insert(
        current_paragraph().begin() + cursor_pos_y + 1, current_paragraph()[cursor_pos_y].substr(cursor_pos_x));
    current_paragraph()[cursor_pos_y].erase(
        current_paragraph()[cursor_pos_y].begin() + cursor_pos_x, current_paragraph()[cursor_pos_y].end());
    change_cursor(0, 1);
    cursor_pos_x = 0;
}
void editor::insert_character(const char& c)
{
    current_paragraph()[cursor_pos_y].insert(current_paragraph()[cursor_pos_y].begin() + cursor_pos_x, c);
    change_cursor(1, 0);
}
void editor::toggle_side()
{
    if (state::current_state == state::states::writing_one) {
        state::current_state = state::states::writing_two;
    } else if (state::current_state == state::states::writing_two) {
        state::current_state = state::states::writing_one;
    }
    std::swap(last_cursor_pos_x, cursor_pos_x);
    std::swap(last_cursor_pos_y, cursor_pos_y);
}
void editor::push_to_file(std::filesystem::path path)
{
    write_flashcard(unparagraph(paragraph_1), unparagraph(paragraph_2), path);
    clear();
    state::current_state = state::states::writing_one;
}
}
