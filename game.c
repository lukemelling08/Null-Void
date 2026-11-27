//
// Created by Luke Melling on 26/11/2026.
//

#include "game.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

const Class classes[] = {
    {
        .name = "Pointer",
        .description = "Strike hard, deal deadly critical hits more often",
        .max_hp = 50, .accuracy = 6, .critical = 3, .strength = 5,
        .inventory = {{ .name = "Pointer's Sword", .description = "Quick and sharp.", .damage = 4, .accuracy = 2, .critical = 1, .strength = 5, .durability = 120, .type = ITEM_SWORD }},
        .inventory_count = 1,
    },
{
    .name = "Buffer",
    .description = "Absorb heavy hits. Slow but harder to overflow.",
    .max_hp = 75, .accuracy = 3, .critical = 2, .strength = 3,
    .inventory = {{ .name = "Buffer Axe", .description = "Slow, but heavy.", .damage = 6, .accuracy = -1, .critical = -1, .strength = 3, .durability = 120, .type = ITEM_AXE }},
    .inventory_count = 1,
}
};

const int class_count = sizeof(classes) / sizeof(classes[0]);

Entity create_entity(const char *name, const int max_hp, const int level) {
    Entity e = {0};
    strncpy(e.name, name, sizeof(e.name) - 1);
    e.max_hp = max_hp;
    e.hp = max_hp;
    e.level = level;
    return e;
}

Entity create_from_class(const Class *c, const char *name) {
    Entity e = create_entity(name, c->max_hp, 1);
    e.accuracy = c->accuracy;
    e.critical = c->critical;
    e.strength = c->strength;
    for (int i = 0; i < c->inventory_count; i++) {
        add_item(&e, c->inventory[i]);
    }
    return e;
}

int add_item(Entity *e, Item item) {
    if (e->inventory_count >= MAX_INVENTORY) return 0;
    e->inventory[e->inventory_count] = item;
    e->inventory_count = e->inventory_count + 1;
    return 1;
}
int get_exp_requirement(int level) {
    return (int)round(10 + 5 * pow(1.15, level));
}
void add_exp(Entity *entity, int amount) {
    entity->exp = entity->exp + amount;
    if (entity->exp >= get_exp_requirement(entity->level)) {
        entity->exp = 0;
        entity->level = entity->level + 1;
    }
}
void kill(Entity *to_kill, Entity *killer) {
    add_exp(killer,  (int)round(2 + pow(1.05, to_kill->level) ));
}
void attack(Entity *attacker, Entity *target) {
    Item weapon = attacker->inventory[0];
    int damage = (int)ceil(weapon.damage * (1 + (attacker->level-1)*0.15));
    target->hp = target->hp - damage;
    if (target->hp < 0) {
        kill(target, attacker);
    }
}