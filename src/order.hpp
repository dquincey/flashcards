#pragma once
#include <vector>
#include "flashcard.hpp"

namespace order {
extern std::array<std::vector<flashcard>, 3> list;
flashcard& get_next();
void shuffle_cards();
void resort();
void randomise_next();
void list_orders();
}
