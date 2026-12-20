#pragma once
#include "state.hpp"
#include "reader.hpp"
#include <filesystem>
namespace event {
void flip();
void assess(int level);
void start_drilling(std::filesystem::path path);
void start_editing(std::filesystem::path path);
}
