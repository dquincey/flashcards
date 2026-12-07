#include <fstream>
#include <iostream>
#include "flashcard.hpp"
#include "reader.hpp"
#include "writer.hpp"
#include <print>

int main()
{
    std::vector<flashcard> thing = { flashcard("hello", "hi"), flashcard("wassa", "ni hao") };
    writer::write_flashcards(thing, "flashcards");
    for (flashcard i : reader::read_file("flashcards")) {
        std::println("{} , {}", i.side_one, i.side_two);
    }
}
