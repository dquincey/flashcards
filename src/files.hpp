#pragma once
#include <filesystem>
#include <cstdlib>

namespace files {
extern std::filesystem::path root;
void create_flashcard_directory();
void list_files();
void create_directory(std::filesystem::path path, std::string name);
void create_file(std::filesystem::path file_path, std::string file_name);
}
