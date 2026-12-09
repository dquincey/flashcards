#include <fstream>
#include <iostream>
#include "draw.hpp"
#include "flashcard.hpp"
#include "reader.hpp"
#include "writer.hpp"
#define TB_IMPL
#include "termbox2.h"
#include "order.hpp"
#include "state.hpp"
#include "event.hpp"
#include "iostream"
#include <print>

bool running = true;
int main()
{
    tb_init();
    tb_event ev;
    tb_clear();
    tb_present();
    reader::sort_flashcards("flashcards");
    order::randomise_next();
    state::current_state = state::states::flashcard_closed;
    while (running && state::current_state != state::states::set_done) {
        tb_clear();

        if (state::current_state == state::states::flashcard_closed) {
            draw::display_flashcard(order::get_next(), false);
        }
        if (state::current_state == state::states::flashcard_open) {
            draw::display_flashcard(order::get_next(), true);
        }

        tb_present();

        tb_poll_event(&ev);
        if (ev.ch == 'q') {
            running = false;
        }
        switch (state::current_state) {
        case state::states::set_done:
            running = false;
            break;
        case state::states::flashcard_closed:
            event::flip();
            break;
        case state::states::flashcard_open:
            if (ev.ch == '1' || ev.ch == '2' || ev.ch == '3') {
                event::assess(ev.ch - '0' - 1);
                state::current_state = state::states::flashcard_closed;
                order::randomise_next();
            }
            break;
        default:
            running = false;
            break;
        }
    }
    tb_shutdown();
}
