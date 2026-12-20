#include "order.hpp"
#include "flashcard.hpp"
#include <print>

flashcard::flashcard(std::string s1, std::string s2, int pri, int i, std::string f)
    : side_one(s1)
    , side_two(s2)
    , priority(pri)
    , index(i)
    , file(f)

{
    priority = std::clamp(priority, 0, 2);
}

void flashcard::print_flashcard()
{
    std::println("s1: {}, s2: {}, priority: {}", side_one, side_two, priority);
}
