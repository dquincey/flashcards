#include "flashcard.hpp"
#include "order.hpp"
#include <print>
flashcard::flashcard(std::string s1, std::string s2, int pri)
    : side_one(s1)
    , side_two(s2)
    , priority(pri)
{
    priority = std::clamp(priority, 0, 2);
}

void flashcard::print_flashcard() { std::println("s1: {}, s2: {}, priority: {}", side_one, side_two, priority); }
