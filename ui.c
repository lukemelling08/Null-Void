//
// Created by Luke Melling on 26/11/2026.
//

#include "ui.h"

#include <locale.h>
#include <ncurses.h>
#include <string.h>

#include "game.h"
#define GAME_VERSION "v0.1"
#define MAX_LOG_LINES 4
#define LOG_WIDTH 64
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

enum {
    PAIR_NORMAL = 1,
    PAIR_SELECTED,
    PAIR_HP_GOOD,
    PAIR_HP_LOW,
    PAIR_XP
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
static const char *class_selection_options[CLASS_COUNT];
static const char *class_selection_descriptions[CLASS_COUNT];
static const char *lobby_options[] = { "Continue", "Inventory", "Travel", "Rest" };

const Menu main_menu     = { "Main Menu",       main_options, main_descriptions,    ARRAY_LEN(main_options) };
const Menu settings_menu = { "Settings", settings_options, NULL, ARRAY_LEN(settings_options) };
const Menu class_selection_menu     = { "Choose a Class", class_selection_options, class_selection_descriptions,CLASS_COUNT };
const Menu lobby_menu = { NULL, lobby_options, NULL, ARRAY_LEN(lobby_options) };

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

int ui_show_action_bar(const Menu *m) {
    return ui_action_bar(m->options, m->count);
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

void ui_title(int y, int x) {
    for (int i = 0; i < title_lines; i++) {
        mvprintw(y + i, x, "%s", title_art[i]);
    }
    move(y + title_lines + 1, x);
}

static void build_class_menu(void) {
    for (int i = 0; i < CLASS_COUNT; i++) {
        class_selection_options[i] = classes[i].name;
        class_selection_descriptions[i] = classes[i].description;
    }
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
        init_pair(PAIR_HP_GOOD, COLOR_GREEN, -1);
        init_pair(PAIR_HP_LOW,  COLOR_RED,   -1);
        init_pair(PAIR_XP,      COLOR_CYAN,  -1);
    }
    build_class_menu();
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
        for (int i = 0; i < MAX_LOG_LINES - 1; i++) {
            strcpy(message_log[i], message_log[i + 1]);
        }
        log_lines--;
    }
    strncpy(message_log[log_lines], msg, LOG_WIDTH-1);
    message_log[log_lines][LOG_WIDTH-1] = '\0';
    log_lines++;
}

int ui_pause(void) {
    refresh();
    return getch();
}

static void draw_bar(int y, int x, int cur, int max, int width, int pair) {
    if (cur < 0) cur = 0;
    if (cur > max) cur = max;
    int filled = max > 0 ? cur * width / max : 0;

    mvaddch(y, x, '[');
    attron(COLOR_PAIR(pair));
    for (int i = 0; i < width; i++) addch(i < filled ? '#' : '-');
    attroff(COLOR_PAIR(pair));
    addch(']');
}

static void draw_panel(int y, int x, int h, int w, const char *title) {
    for (int r = 1; r < h - 1; r++) {
        mvhline(y + r, x + 1, ' ', w - 2);
    }
    draw_box(y, x, h, w);
    if (title) mvprintw(y, x + 2, " %s ", title);
}

static void draw_stat_bar(int y, int x, const char *label, int cur, int max, int bar_w, int pair) {
    if (cur < 0) cur = 0;
    mvprintw(y, x, "%s ", label);
    draw_bar(y, x + (int)strlen(label) + 1, cur, max, bar_w, pair);
    printw(" %d/%d", cur, max);
}

static int hp_pair(int hp, int max_hp) {
    return (hp * 10 < max_hp * 3) ? PAIR_HP_LOW : PAIR_HP_GOOD;
}

static void draw_weapon(int y, int x, int max_w, const Item *wpn) {
    if (!wpn) {
        mvprintw(y, x, "Weapon: none");
        return;
    }
    mvprintw(y, x, "Weapon: %.*s", max_w - 8, wpn->name);
    mvprintw(y + 1, x + 2, "DMG %d  ACC %+d  CRIT %+d  STR %+d",
             wpn->damage, wpn->accuracy, wpn->critical, wpn->strength);
}

void ui_stats(int y, int x, int w, const Entity *e) {
    const int left  = x + 2;
    const int inner = w - 4;
    const int bar_w = inner - 14;

    char title[48];
    snprintf(title, sizeof(title), "%s  Lv %d", e->name, e->level);
    draw_panel(y, x, STATS_H, w, title);

    draw_stat_bar(y + 1, left, "HP", e->hp, e->max_hp, bar_w, hp_pair(e->hp, e->max_hp));

    mvprintw(y + 2, left, "ACC %d  CRIT %d  STR %d",
             e->accuracy, e->critical, e->strength);

    draw_weapon(y + 3, left, inner,
                e->inventory_count > 0 ? &e->inventory[0] : NULL);

    mvprintw(y + 5, left, "Inventory %d/%d  (i to open)",
             e->inventory_count, MAX_INVENTORY);

    int req = get_exp_requirement(e->level);
    draw_stat_bar(y + 6, left, "XP", (int)e->exp, req, bar_w, PAIR_XP);
}

static void draw_description(int y, int x, int h, int w, const char *text) {
    draw_panel(y, x, h, w, NULL);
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

int ui_action_bar(const char *options[], int count) {
    int start_y, start_x;
    getyx(stdscr, start_y, start_x);

    ui_footer("←, TAB, → navigate · enter select");

    int selected = 0;

    while (1) {
        int col = start_x;
        for (int i = 0; i < count; i++) {
            int pair = (i == selected) ? PAIR_SELECTED : PAIR_NORMAL;
            attron(COLOR_PAIR(pair));
            const char lb = (i == selected) ? '[' : ' ';
            const char rb = (i == selected) ? ']' : ' ';
            mvprintw(start_y, col, "%c %s %c", lb, options[i], rb);
            attroff(COLOR_PAIR(pair));
            col += (int)strlen(options[i]) + 4 + 3;
        }
        refresh();
        int pressed = getch();
        switch (pressed) {
            case KEY_LEFT:
                selected = (selected - 1 + count) % count;
                break;
            case KEY_RIGHT:
            case '\t':
                selected = (selected + 1) % count;
                break;
            case KEY_ENTER:
            case '\n':
                move(start_y + 1 + count, start_x);
                return selected;
        }
    }
}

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
                move(start_y + 1, start_x);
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