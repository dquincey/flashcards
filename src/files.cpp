#include "files.hpp"

namespace files {
std::filesystem::path root = std::filesystem::path(std::getenv("HOME")) / "Flashcards";
void create_flashcard_directory() { std::filesystem::create_directories(root); }
}
