#pragma once
#include <algorithm>
#include <string>
#include "state.hpp"

struct flashcard {
    static inline void start_drilling() { state::current_state = state::states::flashcard_closed; };
    std::string side_one;
    std::string side_two;
    int priority;
    flashcard(std::string s1, std::string s2, int pri);
    void print_flashcard();
};
