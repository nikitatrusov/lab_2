#ifndef PLAYER_H
#define PLAYER_H


#include "inventory.h"
#include "interactions.h"
#include "effects.h"
#include "config.h"


typedef struct Statistics{
    int total_resources_gathered;
    int total_boosts_gathered;
    int total_monsters_killed;
    int total_steps_done;
    int max_floor_achieved;
    int max_damage_done;
    int max_damage_got;
    int min_time_perfloor;
    int time_ingame;
    int start_time;
    int end_time;
    int floor_start_time;
    int current_floor_time;
} Statistics;


typedef struct Player{
    int max_health;
    int cur_health;
    int max_stamina;
    int cur_stamina;
    int attack;
    int armor;
    int gold;
    int playerX, playerY;
    char last_event[128];
    char player_name[MAX_USER_NAME_LEN];
    ActiveEffect effects[MAX_EFFECTS];
    Statistics stats;
    int achievements[MAX_ACHIEVEMENTS]
} Player;


extern Player *Nikra;
extern GameState game;


void character_creation();
void character_showcase();

#endif