#pragma once
#include <algorithm>
#include <string>
#include "state.hpp"
struct flashcard {
    std::string side_one;
    std::string side_two;
    int priority;
    int index;
    std::string file;
    flashcard(std::string s1, std::string s2, int pri, int i, std::string file);
    void print_flashcard();
};
