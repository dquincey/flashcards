#pragma once
#include "state.hpp"
#include "reader.hpp"
namespace event {
void flip();
void assess(int level);
void start_drilling(std::string file_name);
void start_editing();
}
