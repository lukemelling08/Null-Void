//
// Created by Luke Melling on 26/11/2026.
//

#include "ui.h"

#include <locale.h>
#include <ncurses.h>
#include <string.h>
#define MAX_LOG_LINES 4
#define LOG_WIDTH 64
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

enum {
    PAIR_NORMAL = 1,
    PAIR_SELECTED
};

static const char *main_options[] = { "New Game", "Load Game", "Settings", "Github", "Quit" };
static const char *settings_options[] = { "Option 1", "Option 2", "Back to Main Menu" };

const Menu main_menu     = { "Main Menu",       main_options,     ARRAY_LEN(main_options) };
const Menu settings_menu = { "Settings", settings_options, ARRAY_LEN(settings_options) };

static const char *title_art[] = {
    "    ▄▄     ▄▄▄    ▄▄ ▄▄      ▄▄▄▄         ▄▄▄                   ",
    "   ██▄   ██▀      ██ ██    ██  ██       █▀██  ██▀▀           █▄",
    "   ███▄  ██       ██ ██    ▀██▄█▀         ██  ██       ▀▀    ██",
    "   ██ ▀█▄██ ██ ██ ██ ██    ▄████▄▄█▀      ██  ██ ▄███▄ ██ ▄████",
    "   ██   ▀██ ██ ██ ██ ██   ██▀  ██▄        ██▄ ██ ██ ██ ██ ██ ██",
    " ▀██▀    ██▄▀██▀█▄██▄██   ▀█▄▄██▀▀█▄       ▀███▀▄▀███▀▄██▄█▀███",
};
static const int title_lines = sizeof(title_art) / sizeof(title_art[0]);

int ui_show_menu(const Menu *m) {
    return ui_list_menu(m->title, m->options, m->count);
}

void ui_title(int y, int x) {
    for (int i = 0; i < title_lines; i++) {
        mvprintw(y + i, x, "%s", title_art[i]);
    }
    move(y + title_lines + 1, x);   // leave the cursor below, with a gap
}

static int log_lines = 0;
static char message_log[MAX_LOG_LINES][LOG_WIDTH];

void ui_init(void) {
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(PAIR_NORMAL, COLOR_WHITE, -1);
        init_pair(PAIR_SELECTED, COLOR_YELLOW, -1);
    }
}

void ui_move(int y, int x) {
    move(y, x);
}

void ui_clear(void) {
    clear();
    move(0, 0);
}

void ui_message(const char *msg) {
    if (log_lines == MAX_LOG_LINES) {
        // full: shift everything up one, dropping the oldest
        for (int i = 0; i < MAX_LOG_LINES - 1; i++) {
            strcpy(message_log[i], message_log[i + 1]);
        }
        log_lines--;
    }
    strncpy(message_log[log_lines], msg, LOG_WIDTH-1);
    message_log[log_lines][LOG_WIDTH-1] = '\0';
    log_lines++;
}

void ui_pause(void) {

}

int ui_action_bar(const char *options[], int count);

int ui_list_menu(const char *title, const char *options[], int count) {
    int start_y, start_x;
    getyx(stdscr, start_y, start_x);

    int width = 0;
    for (int i = 0; i < count; i++) {
        int len = (int)strlen(options[i]);
        if (len > width) width = len;
    }
    int selected = 0;

    while (1) {
        if (title) mvprintw(start_y, start_x, "%s", title);
        for (int i = 0; i < count; i++) {
            int pair = (i == selected) ? PAIR_SELECTED : PAIR_NORMAL;
            attron(COLOR_PAIR(pair));
            char lb = (i == selected) ? '>' : ' ';

            mvprintw(start_y + 1 + i, start_x + 2, "%c %s", lb, options[i]);
            attroff(COLOR_PAIR(pair));
        }
        refresh();

        int pressed = getch();
        switch (pressed) {
            case KEY_UP:
            case 'w':
                selected = (selected - 1 + count) % count;
                break;
            case KEY_DOWN:
            case 's':
                selected = (selected + 1) % count;
                break;
            case KEY_ENTER:
            case '\n':
                move(start_y + 1 + count, start_x);
                return selected;
            case KEY_LEFT:
            case 'q':
            case 27:
                move(start_y + 1 + count, start_x);
                return -1;
        }
    }
}

void ui_end(void) {
    endwin();
}