//
// Created by Luke Melling on 26/11/2026.
//

#ifndef NULLANDVOID_UI_H
#define NULLANDVOID_UI_H

typedef struct {
    const char *title;
    const char **options;
    const char **descriptions;
    int count;
} Menu;

extern const Menu main_menu;
extern const Menu settings_menu;

void ui_title(int y, int x);
void ui_init(void);
void ui_end(void);
void ui_clear(void);
void ui_move(int y, int x);
void ui_message(const char *msg);
void ui_pause(void);

int ui_show_menu(const Menu *m);
int ui_list_menu(const char *title, const char *options[],  const char *descriptions[], int count);
int ui_action_bar(const char *options[], int count);

#endif //NULLANDVOID_UI_H
