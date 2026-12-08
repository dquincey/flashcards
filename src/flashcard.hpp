#pragma once
#include <algorithm>
#include <string>

struct flashcard {
    std::string side_one;
    std::string side_two;
    int priority;
    flashcard(std::string s1, std::string s2, int pri);
    void print_flashcard();
};
