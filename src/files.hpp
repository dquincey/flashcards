#pragma once
#include <filesystem>
#include <vector>
#include <cstdlib>
#include <functional>

namespace files {
extern std::filesystem::path root;
void create_flashcard_directory();
void list_files();
void create_directory(std::filesystem::path path, std::string name);
void create_file(std::filesystem::path file_path, std::string file_name);

enum function_type {
    EDIT,
    DRILL,
};
class file_display {
public:
    void move_focus(int change);
    std::vector<std::string> get_file_names();
    std::vector<std::filesystem::path> get_paths();
    std::vector<std::function<void()>> get_functions();
    file_display(function_type type);

private:
    std::function<void()> file_function;
    std::vector<std::string> file_names;
    std::vector<std::filesystem::path> file_paths;
};
}
