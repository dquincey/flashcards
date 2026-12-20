#pragma once
#include "flashcard.hpp"
#include "order.hpp"
#include "state.hpp"
#include <filesystem>

namespace writer {
void write_flashcards(std::vector<flashcard> fl, std::string file_name);
std::vector<std::string> get_paragraph(std::string str);
class editor {
public:
    void render();
    void insert_character(const char& c);
    void change_cursor(int x, int y);
    void backspace();
    void newline();
    void toggle_side();
    void push_to_file(std::filesystem::path path);
    editor(std::string s1, std::string s2);

private:
    int cursor_pos_x, cursor_pos_y;
    int last_cursor_pos_x, last_cursor_pos_y;

    std::vector<std::string>& other_paragraph();
    std::vector<std::string> paragraph_1;
    std::vector<std::string> paragraph_2;
    std::vector<std::string>& current_paragraph();
};
}
