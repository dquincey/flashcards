#pragma once
#include <filesystem>
#include <vector>
#include <cstdlib>

namespace files {
extern std::filesystem::path root;
void create_flashcard_directory();
void list_files();
void create_directory(std::filesystem::path path, std::string name);
void create_file(std::filesystem::path file_path, std::string file_name);

class file_display {
public:
    void render();
    void move_focus(int change);
    int get_focus();
    std::filesystem::path get_current_file();
    std::vector<std::string> get_file_names();
    file_display();

private:
    int focus = 0;
    std::vector<std::string> file_names;
    std::vector<std::filesystem::path> file_paths;
};
}
