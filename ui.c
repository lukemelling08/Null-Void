//
// Created by Luke Melling on 26/11/2026.
//

#include "ui.h"

#include <locale.h>
#include <ncurses.h>
#include <string.h>
#define GAME_VERSION "v0.1"
#define MAX_LOG_LINES 4
#define LOG_WIDTH 64
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

enum {
    PAIR_NORMAL = 1,
    PAIR_SELECTED
};

static const char *main_options[] = { "New Game", "Load Game", "Settings", "Github", "Quit" };
static const char *main_descriptions[] = {
    "Begin your journey\nStarts a new game on a blank save file",
    "Continue the last saved progress",
    "Configure your experience",
    "Read about the project on Github",
    "Quit the game and return to a blank terminal"
};
static const char *settings_options[] = { "Option 1", "Option 2", "Back to Main Menu" };

const Menu main_menu     = { "Main Menu",       main_options, main_descriptions,    ARRAY_LEN(main_options) };
const Menu settings_menu = { "Settings", settings_options, NULL, ARRAY_LEN(settings_options) };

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
    return ui_list_menu(m->title, m->options, m->descriptions, m->count);
}

void ui_footer(const char *hint) {
    int y = LINES - 1;

    attron(A_DIM);
    mvhline(y - 1, 0, ACS_HLINE, COLS);
    mvprintw(y, 1, "%s", hint);
    mvprintw(y, COLS - (int)strlen(GAME_VERSION) - 1, "%s", GAME_VERSION);
    attroff(A_DIM);
}

static void draw_box(int y, int x, int h, int w) {
    mvaddch(y, x, ACS_ULCORNER);
    mvhline(y, x + 1, ACS_HLINE, w - 2);
    mvaddch(y, x + w - 1, ACS_URCORNER);
    mvvline(y + 1, x, ACS_VLINE, h - 2);
    mvvline(y + 1, x + w - 1, ACS_VLINE, h - 2);
    mvaddch(y + h - 1, x, ACS_LLCORNER);
    mvhline(y + h - 1, x + 1, ACS_HLINE, w - 2);
    mvaddch(y + h - 1, x + w - 1, ACS_LRCORNER);
}

static void draw_description(int y, int x, int h, int w, const char *text) {
    for (int r = 1; r < h - 1; r++) {
        mvhline(y + r, x + 1, ' ', w - 2);
    }
    draw_box(y, x, h, w);

    const int left = x + 2;
    const int right = x + w - 2;
    const int bottom = y + h - 1;

    int row = y + 1, col = left;
    const char *p = text;

    while (*p && row < bottom) {
        if (*p == '\n') {
            row++;
            col = left;
            p++;
            continue;
        }
        if (*p == ' ') {
            if (col > left) col++;
            p++;
            continue;
        }

        int len = 0;
        while (p[len] && p[len] != ' ' && p[len] != '\n') len++;

        if (col + len > right && col > left) {
            row++;
            col = left;
            if (row >= bottom) break;
        }

        for (int i = 0; i < len; i++) {
            if (col < right) mvaddch(row, col++, p[i]);
        }
        p += len;
    }
}

void ui_title(int y, int x) {
    for (int i = 0; i < title_lines; i++) {
        mvprintw(y + i, x, "%s", title_art[i]);
    }
    move(y + title_lines + 1, x);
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

int ui_list_menu(const char *title, const char *options[], const char *descriptions[], const int count) {
    int start_y, start_x;
    getyx(stdscr, start_y, start_x);

    ui_footer("↑↓ navigate · enter select · q back");

    int width = 0;
    for (int i = 0; i < count; i++) {
        int len = (int)strlen(options[i]);
        if (len > width) width = len;
    }
    int selected = 0;

    const int box_w = 28;
    const int box_h = count + 2 > 5 ? count + 2 : 5;   // at least 5 tall
    const int box_x = start_x + 2 + width + 6;

    while (1) {
        if (title) mvprintw(start_y, start_x, "%s", title);
        for (int i = 0; i < count; i++) {
            int pair = (i == selected) ? PAIR_SELECTED : PAIR_NORMAL;
            attron(COLOR_PAIR(pair));
            char lb = (i == selected) ? '>' : ' ';

            mvprintw(start_y + 1 + i, start_x + 2, "%c %s", lb, options[i]);
            attroff(COLOR_PAIR(pair));
        }

        if (descriptions) {
            draw_description(start_y + 1, box_x, box_h, box_w, descriptions[selected]);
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