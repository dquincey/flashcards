#include "writer.hpp"
#include <format>
#include <fstream>
#include <vector>
namespace writer {
void write_flashcards(std::vector<flashcard> fl, std::string file_name)
{
    std::ofstream file(std::format("{}.txt", file_name));
    std::string final;
    for (flashcard i : fl) {
        final += std::format("\"{}\" \"{}\" \"{}\"\n", i.side_one, i.side_two, i.priority);
    }
    file << final;
    file.close();
}
}
