#pragma once
#include "menu.hpp"

namespace state {
enum class states {
    flashcard_open,
    flashcard_closed,
    menu,
    set_done,
    writing_one,
    writing_two,
};

extern states current_state;

extern bool textbox_open;
}
