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
std::array<std::vector<flashcard>, 3> list;

static std::random_device rd;
static std::mt19937 gen(rd());
static int next;

int random_number()
{
    std::uniform_int_distribution<int> dist(1, 10);

    return dist(gen);
}

void randomise_next()
{
    auto next_level = []() -> int {
        int rand = random_number();
        if (rand > 4) {
            return 0;
        } else {
            return 1;
        }
    };
    if (list[1].empty() && list[0].empty()) {
        state::current_state = state::states::set_done;
        return;
    }
    int nl = next_level();
    if (list[nl].empty()) {
        next = nl == 1 ? 0 : 1;
        return;
    }
    next = nl;
}
flashcard& get_next() { return list[next].front(); }
void resort()
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < static_cast<int>(list[i].size()); j++) {
            if (list[i][j].priority != i) {
                list[list[i][j].priority].emplace_back(std::move(list[i][j]));
                list[i].erase(list[i].begin() + j);
                j--;
            } else {
                std::rotate(list[i].begin() + j, list[i].begin() + j + 1, list[i].end());
            }
        }
    }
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
