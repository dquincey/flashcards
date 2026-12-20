cmake_minimum_required(VERSION 3.23)
project(flashcards VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# target_link_libraries(flashcards PRIVATE termbox2)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(flashcards 
src/termbox2.h
src/flashcard.cpp
src/order.cpp
src/draw.cpp
src/main.cpp
src/reader.cpp
src/writer.cpp
src/event.cpp
src/state.cpp
src/menu.cpp
src/files.cpp
src/textbox.cpp
)

