#pragma once
#include "flashcard.hpp"
#include "order.hpp"

namespace writer {
void write_flashcards(std::vector<flashcard> fl, std::string file_name);

class editor {
public:
    void render();
    void insert_character(const char& c);
    void change_cursor(int x, int y);
    void backspace();
    void newline();
    editor(std::string s);

private:
    int cursor_pos_x = 0, cursor_pos_y = 0;
    std::vector<std::string> paragraph;
};
}
