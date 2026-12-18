#include <stdio.h>
#include "achievements.h"
#include "config.h"


typedef struct {
    const char *name;
    const char *desc;
    int gold, attack, armor;   // награда
} AchInfo;

static const AchInfo ACH[MAX_ACHIEVEMENTS] = {
    {"Первая кровь",  "Победить 1 монстра",        10, 0, 0},
    {"Охотник",       "Победить 10 монстров",      50, 0, 0},
    {"Сборщик",       "Добыть 20 ресурсов",        20, 0, 0},
    {"Путник",        "Пройти 100 шагов",          10, 0, 0},
    {"Марафонец",     "Пройти 1000 шагов",         50, 0, 0},
    {"Спелеолог",     "Спуститься на 5-й этаж",    50, 0, 0},
    {"Богач",         "Накопить 500 золота",        0, 0, 1},
    {"Усилитель",     "Собрать 5 усилений",         0, 2, 0},
    {"Стойкий",       "Получить удар в 50 урона",   0, 0, 1},
    {"Мясорубка",     "Нанести удар в 50 урона",    0, 1, 0},
};

static int is_done(const Player *p, int i) {
    const Statistics *s = &p->stats;
    switch (i) {
        case 0: return s->total_monsters_killed >= 1;
        case 1: return s->total_monsters_killed >= 10;
        case 2: return s->total_resources_gathered >= 20;
        case 3: return s->total_steps_done >= 100;
        case 4: return s->total_steps_done >= 1000;
        case 5: return s->max_floor_achieved >= 5;
        case 6: return p->gold >= 500;
        case 7: return s->total_boosts_gathered >= 5;
        case 8: return s->max_damage_got >= 50;
        case 9: return s->max_damage_done >= 50;
    }
    return 0;
}

void check_achievements(Player *p) {
    if (!p) return;
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        if (p->achievements[i] || !is_done(p, i)) continue;
        p->achievements[i] = 1;
        p->gold   += ACH[i].gold;
        p->attack += ACH[i].attack;
        p->armor  += ACH[i].armor;
        printf("\n ДОСТИЖЕНИЕ: %s! \n", ACH[i].name);
        printf("    Награда:");
        if (ACH[i].gold)   printf(" +%d золота", ACH[i].gold);
        if (ACH[i].attack) printf(" +%d к атаке", ACH[i].attack);
        if (ACH[i].armor)  printf(" +%d к броне", ACH[i].armor);
        printf("\n");
    }
}

void render_achievements(const Player *p) {
    int n = 0;
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) n += p->achievements[i];
    printf(" Достижения: %d/%d\n", n, MAX_ACHIEVEMENTS);
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++)
        printf("  [%c] %s - %s\n", p->achievements[i] ? 'x' : ' ', ACH[i].name, ACH[i].desc);
}