#include "textbox.hpp"
#include "draw.hpp"
#include <cmath>
#include <format>
#include <iostream>
void textbox::render()
{
    bind_to_middle();
    if (!text.empty()) {
        draw::make_square(x1 - 1, y1, x2 + 1, y2);
        tb_print(string_pos_x, string_pos_y, TB_DEFAULT, TB_DEFAULT, text.c_str());
        tb_set_cursor(string_pos_x + cursor_position, string_pos_y);
    } else {
        tb_hide_cursor();
    }
}
void textbox::bind_to_middle()
{
    x1 = std::floor(tb_width() / 2 - base_length / 2);
    x2 = x1 + base_length;
    if (text.length() > x2 - x1) {
        x1 = static_cast<int>(tb_width() / 2 - text.length() / 2);
        x2 = x1 + text.length();
        string_pos_x = x1 + 1;
    }
    string_pos_x = static_cast<int>((x1 + x2) / 2) - static_cast<int>(text.length() / 2);
}
void textbox::push_char(const char& character)
{
    text.insert(text.begin() + cursor_position, character);
    move_cursor(1);
}
textbox::textbox()
    : x1(std::floor(tb_width() / 2 - base_length / 2))
    , x2(x1 + base_length)
    , y2(tb_height() / 2 + 1)
    , y1(tb_height() / 2 - 1)
    , string_pos_x(x1 + 1)
    , string_pos_y(y1 + 1)
{
    if (text.length() > x2 - x1) {
        x1 = static_cast<int>(tb_width() / 2 - text.length() / 2);
        x2 = x1 + text.length();
        string_pos_x = x1 + 1;
    }
    string_pos_x = static_cast<int>((x1 + x2) / 2) - static_cast<int>(text.length() / 2);
}

textbox::textbox(std::string newtext)
    : x1(std::floor(tb_width() / 2 - base_length / 2))
    , x2(x1 + base_length)
    , y2(tb_height() / 2 + 1)
    , y1(tb_height() / 2 - 1)
    , text(newtext)
    , string_pos_x(x1 + 1)
    , string_pos_y(y1 + 1)
{
    if (text.length() > x2 - x1) {
        x1 = static_cast<int>(tb_width() / 2 - text.length() / 2);
        x2 = x1 + text.length();
        string_pos_x = x1 + 1;
    }
    string_pos_x = static_cast<int>((x1 + x2) / 2) - static_cast<int>(text.length() / 2);
}

void textbox::backspace()
{
    if (!text.empty() && cursor_position - 1 >= 0) {
        text.erase(cursor_position - 1, 1);
        move_cursor(-1);
    }
}
void textbox::move_cursor(int change)
{
    if (cursor_position + change >= 0 && cursor_position + change <= text.size()) {
        cursor_position += change;
    }
}
void textbox::clear()
{
    text = "";
    cursor_position = 0;
}
const std::string& textbox::get_text() const
{
    return text;
}

void textbox::set_text(std::string str)
{
    text = str;
    cursor_position = text.size();
}
