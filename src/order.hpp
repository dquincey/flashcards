#pragma once
#include <vector>
#include "flashcard.hpp"

namespace order {
extern std::array<std::vector<int>, 3> index_list;
extern std::vector<flashcard> flashcard_list;
flashcard& get_next();
void shuffle_cards();
void resort();
void randomise_next();
void list_orders();
}
