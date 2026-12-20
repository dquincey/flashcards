#pragma once
#include <functional>
#include <string>
#include <vector>
class menu {
public:
    static inline menu* current;
    static void switch_to(menu* m);
    void down();
    void up();
    void confirm();
    void show();
    void hide();
    void render();
    void set_commands(std::vector<std::function<void()>> commands);
    int get_focus();
    menu(std::vector<std::string> new_opts, bool enable, int X, int Y, int pad_x, int pad_y);

private:
    int focus;
    std::vector<std::function<void()>> opt_commands;
    std::vector<std::string> opts;
    bool enabled;
    int x1, y1, x2, y2, padding_x, padding_y;
};
