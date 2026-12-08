#include "order.hpp"
#include "flashcard.hpp"
#include <algorithm>
#include <random>
#include <iostream>
#include <vector>
#include <array>
namespace order {
std::array<std::vector<flashcard>, 3> list;

static std::random_device rd;
static std::mt19937 gen(rd());

int random_number()
{
    std::uniform_int_distribution<int> dist(1, 10);

    return dist(gen);
}

flashcard get_next()
{
    auto next_level = []() -> int {
        int rand = random_number();
        if (rand > 4) {
            return 0;
        } else if (rand > 2) {
            return 1;
        } else {
            return 2;
        }
    };
    int nl = next_level();
    while (list[nl].empty()) {
        nl = next_level();
    }
    return list[nl].front();
}

void shuffle_cards()
{
    for (std::vector<flashcard>& i : list) {
        std::shuffle(i.begin(), i.end(), gen);
    }
}
void list_orders()
{
    for (int i = 0; i < 3; i++) {
        std::cerr << "i: " << i << std::endl;
        for (flashcard j : list[i]) {
            std::cerr << j.side_one << " " << j.side_two << std::endl;
        }
    }
}
}
