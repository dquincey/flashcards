#include "files.hpp"
#include "draw.hpp"
#include "event.hpp"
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
        }
    }
}

file_display::file_display(function_type type)
{
    if (type == EDIT) {
        file_function = [&]() { };
    }
    if (type == DRILL) {
        file_function = [&]() {
            std::cerr << "focus is: " << menu::current->get_focus() << std::endl;
            std::cerr << "file: " << file_paths[menu::current->get_focus()].filename() << std::endl;
            event::start_drilling(file_paths[menu::current->get_focus()]);
        };
    }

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

std::vector<std::function<void()>> file_display::get_functions()
{
    std::vector<std::function<void()>> return_vector;
    for (int i = 0; i < static_cast<int>(file_paths.size()); i++) {
        return_vector.emplace_back(file_function);
    }
    return return_vector;
}

std::vector<std::filesystem::path> file_display::get_paths()
{
    return file_paths;
}
}
