#include "event.hpp"
#include "order.hpp"
#include "state.hpp"
#include "reader.hpp"
#include <algorithm>
#include "menu.hpp"

namespace event {
void flip()
{
    if (state::current_state == state::states::flashcard_closed) {
        state::current_state = state::states::flashcard_open;
    }
}
void assess(int level)
{
    if (state::current_state == state::states::flashcard_open) {
        level = std::clamp(level, 0, 2);
        order::get_next().priority = level;
        order::resort();
    }
}
void switch_menu(menu& m) { }

void start_drilling(std::string file_name)
{
    reader::sort_flashcards(file_name);
    state::current_state = state::states::flashcard_closed;
};
void start_editing() { state::current_state = state::states::writing_one; }
}
