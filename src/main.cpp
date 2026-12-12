#include "draw.hpp"
#include "flashcard.hpp"
#include "reader.hpp"
#include "writer.hpp"
#define TB_IMPL
#include "termbox2.h"
#include "order.hpp"
#include "state.hpp"
#include "event.hpp"
#include "menu.hpp"
#define MIDDLE_X static_cast<int>(tb_width() / 2)
#define MIDDLE_Y static_cast<int>(tb_height() / 2)
bool running = true;
int main()
{
    tb_init();
    tb_clear();
    tb_present();
    tb_event ev;

    reader::sort_flashcards("flashcards");
    order::randomise_next();

    menu mini_menu({ "main", "quit" }, false, MIDDLE_X, MIDDLE_Y, 10, 3);
    menu main_menu({ "mini", "quit" }, true, MIDDLE_X, MIDDLE_Y, 10, 3);

    mini_menu.set_commands({ [&]() { menu::switch_to(&main_menu); }, [&]() { running = false; } });
    main_menu.set_commands({ [&]() { menu::switch_to(&mini_menu); }, [&]() { running = false; } });

    state::current_state = state::states::menu;

    while (running && state::current_state != state::states::set_done) {
        tb_clear();

        switch (state::current_state) {
        case state::states::flashcard_closed:
            draw::display_flashcard(order::get_next(), false);
            break;
        case state::states::flashcard_open:
            draw::display_flashcard(order::get_next(), false);
            break;
        case state::states::menu:
            menu::current->render();
            break;
        default:
            break;
        }

        tb_present();

        tb_poll_event(&ev);
        if (ev.ch == 'q') {
            running = false;
        }
        switch (state::current_state) {
        case state::states::menu:
            menu::current->render();
            if (ev.ch == 'j') {
                menu::current->down();
            }
            if (ev.ch == 'k') {
                menu::current->up();
            }
            if (ev.key == TB_KEY_ENTER) {
                menu::current->confirm();
            }
            break;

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
