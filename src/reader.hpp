#pragma once
#include <fstream>
#include <string>
#include <vector>
#include "flashcard.hpp"
namespace reader {
std::vector<flashcard> read_file(std::string file_name);
void display_flashcard(flashcard fl);
void sort_flashcards(std::string filename);
}
