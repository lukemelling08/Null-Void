#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "ui.h"

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "ui.h"

typedef enum { SCREEN_MAIN, SCREEN_SETTINGS, SCREEN_CLASS_SELECT, SCREEN_STATS, SCREEN_QUIT } Screen;

static Screen main_screen(void) {
    switch (ui_show_menu(&main_menu)) {
        case 0:  return SCREEN_CLASS_SELECT;
        case 2:  return SCREEN_SETTINGS;
        case 3:
            system("open https://github.com/lukemelling08/Null-Void >/dev/null 2>&1");
            return SCREEN_MAIN;
        case 4:
        case -1: return SCREEN_QUIT;
        default: return SCREEN_MAIN;
    }
}

static Screen settings_screen(void) {
    switch (ui_show_menu(&settings_menu)) {
        case 2:
        case -1: return SCREEN_MAIN;
        default: return SCREEN_SETTINGS;
    }
}

static Screen class_select_screen(Entity *player) {
    const int choice = ui_show_menu(&class_selection_menu);
    if (choice == -1) return SCREEN_MAIN;

    const char *name = getenv("USER");
    if (!name) name = "Player";

    *player = create_from_class(&classes[choice], name);
    return SCREEN_STATS;
}

static Screen stats_screen(const Entity *player) {
    ui_stats(8, 32, 44, player);
    ui_pause();
    return SCREEN_MAIN;
}

int main(void) {
    ui_init();
    ui_clear();
    ui_title(1, 2);

    Entity player = {0};

    Screen screen = SCREEN_MAIN;
    while (screen != SCREEN_QUIT) {
        ui_clear();
        ui_title(1, 2);
        move(8, 12);

        int choice;
        switch (screen) {
            case SCREEN_MAIN: screen = main_screen(); break;
            case SCREEN_SETTINGS: screen = settings_screen(); break;
            case SCREEN_CLASS_SELECT: screen = class_select_screen(&player); break;
            case SCREEN_STATS: screen = stats_screen(&player); break;
            case SCREEN_QUIT: break;
        }
    }
    ui_end();


    //Entity player = create_entity("Player", 20, 1);

    return 0;
}