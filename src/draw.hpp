#pragma once
#include <optional>
#include <string>
#include "flashcard.hpp"
namespace draw {
// void make_square(int x1, int y1, int x2, int y2);

void make_square(int x1, int y1, int x2, int y2, std::optional<std::string> title = std::nullopt);
void display_flashcard(flashcard fl, bool revealed);
void print_paragraph(const std::vector<std::string>& paragraph, int x, int y);
} // namespace draw
