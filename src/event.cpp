#include "event.hpp"
#include "order.hpp"
#include "state.hpp"
#include "reader.hpp"
#include <algorithm>
#include <filesystem>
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
        std::vector<int>& box = order::index_list[order::get_next().priority];
        int& current_priority = order::flashcard_list[box.front()].priority;

        auto iter = box.begin();
        if (order::get_next().priority == level) {
            std::rotate(iter, iter + 1, box.end());
            return;
        } else if (current_priority != level) {
            current_priority = level;
            order::index_list[current_priority].emplace_back(std::move(box.front()));
            box.erase(box.begin());
        }
    }
}
void start_drilling(std::string file_name)
{
    reader::read_file(file_name);
    state::current_state = state::states::flashcard_closed;
};
void start_editing()
{
    state::current_state = state::states::writing_one;
}
}
