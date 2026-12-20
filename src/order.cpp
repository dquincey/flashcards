#include "order.hpp"
#include "flashcard.hpp"
#include <algorithm>
#include <optional>
#include <print>
#include <random>
#include <iostream>
#include "reader.hpp"
#include "termbox2.h"
#include <vector>
#include <array>
#include "state.hpp"
namespace order {

std::array<std::vector<int>, 3> index_list;
std::vector<flashcard> flashcard_list;

static std::random_device rd;
static std::mt19937 gen(rd());
static int next;

int random_number()
{
    std::uniform_int_distribution<int> dist(1, 100);

    return dist(gen);
}

void randomise_next()
{
    auto next_level = []() -> int {
        int rand = random_number();
        if (rand > 45) {
            return 0;
        } else {
            return 1;
        }
    };
    if (index_list[1].empty() && index_list[0].empty()) {
        state::current_state = state::states::set_done;
        return;
    }
    int nl = next_level();
    if (index_list[nl].empty()) {
        next = nl == 1 ? 0 : 1;
        return;
    }
    next = nl;
}
flashcard& get_next() { return flashcard_list[index_list[next].front()]; }
void shuffle_cards()
{
    for (std::vector<int>& i : index_list) {
        std::shuffle(i.begin(), i.end(), gen);
    }
}
void list_orders()
{
    std::cerr << "\n ---------------------" << std::endl;
    for (int i = 0; i < index_list.size(); i++) {
        std::cerr << "i: " << i << std::endl;
        for (int j : index_list[i]) {
            std::cerr << flashcard_list[j].side_one << " " << flashcard_list[j].side_two << std::endl;
        }
    }
}
}
