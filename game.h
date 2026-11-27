//
// Created by Luke Melling on 26/11/2026.
//

#ifndef NULLANDVOID_GAME_H
#define NULLANDVOID_GAME_H

#define MAX_INVENTORY 16
#define CLASS_COUNT 2

typedef enum {
    ITEM_SWORD,
    ITEM_AXE
} ItemType;

typedef struct {
    char name[32];
    const char *description;
    int damage, accuracy, critical, strength;
    double durability;
    ItemType type;
} Item;

typedef struct {
    const char *name;
    const char *description;
    Item inventory[MAX_INVENTORY];
    int max_hp, accuracy, critical, strength;
    int inventory_count;
} Class;

typedef struct {
    char name[32];
    int hp, max_hp, level, accuracy, critical, strength;
    double exp;
    Item inventory[MAX_INVENTORY];
    int inventory_count;
} Entity;

extern const Class classes[CLASS_COUNT];
extern const int class_count;

Entity create_entity(const char *name, int max_hp, int level);
Entity create_from_class(const Class *c, const char *name);
int add_item(Entity *e, Item item);
int get_exp_requirement(int level);
void add_exp(Entity *entity, int amount);
void kill(Entity *to_kill, Entity *killer);
void attack(Entity *attacker, Entity *target);

#endif //NULLANDVOID_GAME_H
