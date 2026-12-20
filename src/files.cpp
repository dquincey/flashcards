#include "files.hpp"
#include <filesystem>
#include <fstream>

namespace files {
std::filesystem::path root = std::filesystem::path(std::getenv("HOME")) / "Flashcards";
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
        if (i.is_directory()) { }
    }
}

class deck {
public:
    void create_file()
    {
        if (std::filesystem::exists(path)) {
            std::ofstream file(root / path / std::format("{}.txt", name));
        }
    }

private:
    std::string name;
    std::filesystem::path path;
};
}
