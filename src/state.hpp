#pragma once
#include "menu.hpp"

namespace state {
enum class states {
    flashcard_open,
    flashcard_closed,
    menu,
    set_done,
};

extern states current_state;

}
