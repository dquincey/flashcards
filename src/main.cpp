#include <fstream>
#include <iostream>
#include "draw.hpp"
#include "flashcard.hpp"
#include "reader.hpp"
#include "writer.hpp"
#define TB_IMPL
#include "termbox2.h"
#include "order.hpp"
#include "iostream"
#include <print>

int main()
{
    tb_init();
    tb_event ev;
    tb_clear();
    tb_present();
    while (true) {
        tb_clear();

        draw::display_flashcard(reader::read_file("flashcards")[3], false);

        tb_present();
        reader::sort_flashcards("flashcards");

        order::list_orders();
        tb_poll_event(&ev);
        if (ev.ch == 'q') {
            break;
        }
    }
    tb_shutdown();
}
