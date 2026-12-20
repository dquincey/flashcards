#include "files.hpp"
#include "draw.hpp"
#include <filesystem>
#include <fstream>
#include <vector>
#include <iostream>

namespace files {
std::filesystem::path root = std::filesystem::path(std::getenv("HOME")) / "Flashcards";
std::vector<std::filesystem::path> file_list;
void create_flashcard_directory()
{
    std::filesystem::create_directories(root);
}
void create_file(std::filesystem::path file_path, std::string file_name)
{
    std::ofstream file(root / file_path / std::format("{}.txt", file_name));
}
void create_directory(std::filesystem::path path, std::string name)
{
    std::filesystem::create_directory(path / name);
}
void list_files()
{
    for (auto i : std::filesystem::directory_iterator(root)) {
        if (i.is_regular_file()) {
            file_list.emplace_back(i.path());
            std::cerr << i.path().filename() << std::endl;
        }
    }
}

file_display::file_display()
{
    list_files();
    file_paths = file_list;
    for (auto i : file_paths) {
        file_names.emplace_back(i.stem());
    }
}
std::vector<std::string> file_display::get_file_names()
{
    return file_names;
}
void file_display::move_focus(int change)
{
    focus += change;
    focus = std::clamp(focus, 0, static_cast<int>(file_paths.size()));
}
std::filesystem::path file_display::get_current_file()
{
    return file_paths[focus];
}
int file_display::get_focus()
{
    return focus;
}
}
