#include <ncurses.h>
#include <stdio.h>

#include "game.h"
#include "ui.h"

int main(void) {
    ui_init();
    ui_clear();
    ui_title(1, 2);

    typedef enum { SCREEN_MAIN, SCREEN_SETTINGS, SCREEN_QUIT } Screen;

    Screen screen = SCREEN_MAIN;
    while (screen != SCREEN_QUIT) {
        ui_clear();
        ui_title(1, 2);
        move(8, 12);

        if (screen == SCREEN_MAIN) {
            int c = ui_show_menu(&main_menu);
            if (c == 2) screen = SCREEN_SETTINGS;
            else if (c == 4 || c == -1) screen = SCREEN_QUIT;
            // 0 = new game, 1 = load, 3 = github: later
        } else if (screen == SCREEN_SETTINGS) {
            int c = ui_show_menu(&settings_menu);
            if (c == 2 || c == -1) screen = SCREEN_MAIN;
        }
    }
    ui_end();

    move(8,29);

    ui_end();

    //Entity player = create_entity("Player", 20, 1);

    return 0;
}
