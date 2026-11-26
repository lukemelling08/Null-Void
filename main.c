#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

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

        int choice;
        switch (screen)
        {
            case(SCREEN_MAIN):
                choice = ui_show_menu(&main_menu);
                switch (choice)
                {
                    case (2):
                        screen = SCREEN_SETTINGS;
                        break;
                    case (3):
                        system("open https://github.com/lukemelling08/Null-Void"); system("xdg-open https://github.com/lukemelling08/Null-Void"); system("start https://github.com/lukemelling08/Null-Void");
                        break;
                    case (4):
                    case (-1):
                        screen = SCREEN_QUIT;
                        break;
                }
                break;
            case(SCREEN_SETTINGS):
                choice = ui_show_menu(&settings_menu);
                switch (choice)
                {
                    case (2):
                    case (-1):
                        screen = SCREEN_MAIN;
                        break;
                }
                break;
        }
    }
    ui_end();


    //Entity player = create_entity("Player", 20, 1);

    return 0;
}
