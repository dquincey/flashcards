#include "draw.hpp"
#include "files.hpp"
#include "flashcard.hpp"
#include "reader.hpp"
#include "writer.hpp"
#define TB_IMPL
#include "termbox2.h"
#include <print>
#include <iostream>
#include "order.hpp"
#include "state.hpp"
#include "event.hpp"
#include "menu.hpp"
#include "files.hpp"
#include "textbox.hpp"
#define MIDDLE_X static_cast<int>(tb_width() / 2)
#define MIDDLE_Y static_cast<int>(tb_height() / 2)
bool running = true;
void quit()
{
    running = false;
}
int main()
{
    files::create_flashcard_directory();
    tb_init();
    tb_clear();
    tb_hide_cursor();
    tb_present();
    tb_event ev;

    menu main_menu({ "Start Drilling", "Editor", "Quit" }, true, MIDDLE_X, MIDDLE_Y, 10, 3);

    files::file_display drill_display(files::DRILL);

    files::file_display editing_display(files::EDIT);

    menu drill_display_menu(drill_display.get_file_names(), false, MIDDLE_X, MIDDLE_Y, 10, 3);

    menu editing_display_menu(editing_display.get_file_names(), false, MIDDLE_X, MIDDLE_Y, 10, 3);

    drill_display_menu.set_commands(drill_display.get_functions());

    editing_display_menu.set_commands(editing_display.get_functions());

    main_menu.set_commands({ [&]() { menu::switch_to(&drill_display_menu); },
        [&]() { menu::switch_to(&editing_display_menu); }, [&]() { quit(); } });

    writer::editor editor;

    writer::write_flashcards({ flashcard("hi", "hello", 1, 0, "flashcards") }, "file");

    state::current_state = state::states::menu;

    while (running) {
        tb_clear();

        if (state::current_state == state::states::flashcard_closed) {
            order::randomise_next();
        }
        switch (state::current_state) {
        case state::states::flashcard_closed:
            draw::display_flashcard(order::get_next(), false);
            break;
        case state::states::flashcard_open:
            draw::display_flashcard(order::get_next(), true);
            break;
        case state::states::menu:
            menu::current->render();
            break;
        case state::states::writing_two:
        case state::states::writing_one:
            editor.render();
            break;
        case state::states::set_done:
            state::current_state = state::states::menu;
            menu::current->render();
            break;
        default:
            state::current_state = state::states::menu;
            menu::current->render();
            break;
        }
        if (state::current_state == state::states::set_done) {
            state::current_state = state::states::menu;
            menu::current->render();
        }

        tb_present();

        tb_poll_event(&ev);

        if (ev.key == TB_KEY_CTRL_Q) {
            quit();
        }
        if (ev.key == TB_KEY_ESC) {
            tb_hide_cursor();
            menu::current = &main_menu;
            state::current_state = state::states::menu;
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
        case state::states::flashcard_closed:
            event::flip();
            break;
        case state::states::flashcard_open:
            if (ev.ch == '1' || ev.ch == '2' || ev.ch == '3') {
                event::assess(ev.ch - '0' - 1);
                state::current_state = state::states::flashcard_closed;
            }
            // order::list_orders();
            break;
        case state::states::writing_two:
        case state::states::writing_one:
            if (ev.key == TB_KEY_ARROW_UP) {
                editor.change_cursor(0, -1);
            }
            if (ev.key == TB_KEY_ARROW_DOWN) {
                editor.change_cursor(0, +1);
            }
            if (ev.key == TB_KEY_ARROW_LEFT) {
                editor.change_cursor(-1, 0);
            }
            if (ev.key == TB_KEY_ARROW_RIGHT) {
                editor.change_cursor(+1, 0);
            }
            if (ev.key == TB_KEY_BACKSPACE2 or ev.key == TB_KEY_BACKSPACE) {
                editor.backspace();
            }
            if (ev.key == TB_KEY_ENTER) {
                editor.newline();
            }
            if (ev.key == TB_KEY_TAB) {
                editor.toggle_side();
            }
            if (ev.key == TB_KEY_BACK_TAB) {
                editor.push_to_file(files::root / writer::editor::edited_file);
            }
            if (ev.ch != 0) {
                editor.insert_character(ev.ch);
            }
            break;
        case state::states::set_done:
            state::current_state = state::states::menu;
            break;
        default:
            running = false;
            break;
        }
    }
    tb_shutdown();
}
