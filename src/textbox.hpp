#include <string>
const int base_length = 30;
class textbox {
private:
    int cursor_position = 0;
    int x1, x2, y1, y2;
    std::string text = "";
    int string_pos_x, string_pos_y;
    std::string title = "";

public:
    void render();
    void push_char(const char& character);
    void set_text(std::string str);
    void bind_to_middle();
    void move_cursor(int change);
    void clear();
    void backspace();

    textbox();
    textbox(std::string newtext);

    const std::string& get_text() const;
};
