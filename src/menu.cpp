#include "menu.hpp"
#include "draw.hpp"
#include "termbox2.h"
#include <cmath>
void menu::down()
{
    if (focus + 1 < static_cast<int>(opts.size())) {
        focus += 1;
    }
}
void menu::up()
{
    if (focus - 1 >= 0) {
        focus -= 1;
    }
}
void menu::confirm()
{
    opt_commands[focus]();
}
void menu::hide()
{
    enabled = false;
};
void menu::render()
{
    draw::make_square(x1, y1, x2, y2);

    int midpoint_y = static_cast<int>((y1 + y2) / 2);
    int start_y = static_cast<int>(midpoint_y - opts.size() / 2);
    for (int i = 0; i < static_cast<int>(opts.size()); i++) {
        auto background = TB_DEFAULT;
        if (i == focus) {
            background = TB_REVERSE;
        }
        int half_of_string = static_cast<int>(opts[i].length() / 2);
        tb_print(x1 + padding_x, start_y + i, TB_DEFAULT, TB_DEFAULT | background, opts[i].c_str());
    }
}
void menu::set_commands(std::vector<std::function<void()>> commands)
{
    opt_commands = commands;
}
menu::menu(std::vector<std::string> new_opts, bool enable, int X, int Y, int pad_x, int pad_y)
    : opts(new_opts)
    , padding_x(pad_x)
    , padding_y(pad_y)

{
    focus = 0;
    int longest = 0;
    for (std::string i : opts) {
        if (i.size() > longest) {
            longest = i.size();
        }
    }

    x1 = X - std::round(longest / 2 + padding_x);
    x2 = X + std::round(longest / 2 + padding_x);
    y1 = Y - std::round(opts.size() / 2 + padding_y);
    y2 = Y + std::round(opts.size() / 2 + padding_y);

    if (enable) {
        current = this;
    }
}

int menu::get_focus()
{
    return focus;
}
void menu::switch_to(menu* m)
{
    current = m;
}
