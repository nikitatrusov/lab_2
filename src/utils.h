#ifndef UTILS_H
#define UTILS_H


#include "config.h"


#include <stddef.h>


typedef struct Player Player;
typedef struct Item Item; 
//Основная структура данных игры

typedef struct GameState{
    int current_hour;
    int current_day;
    int gameState;
    int activeCall;
    int inventory[MAX_INV_SIZE];
} GameState;


typedef struct {
    int  occupied;          /* 1 — файл есть и валиден, 0 — пусто */
    char name[MAX_USER_NAME_LEN];
    int  day;
    int  hour;
    int  gold;
    int  time_ingame;
} SaveSlotInfo;


struct Level;
extern char user_name[MAX_USER_NAME_LEN];


int randRange(int min, int max);
int failsafe_sys_numbers(const char *message_text);
void failsafe_sys_russian(const char *message_text, char *out_message, size_t max_bytes);
void time_showcase(GameState game);
void time_advance(GameState *game);
void item_catalog_reader(void);
void diary_write(GameState *game, struct Level *Level_tower, int mode);
void time_advance_formap(GameState *game);
int ask_state_menu(char *request);
void time_sleep(GameState *game, Player *Nikra);
int save_game(Player *Nikra, GameState *game, char *filename);
int load_game(Player *Nikra, GameState *game, char *filename);
int confirm_overwrite(int slot);
int is_slot_occupied(int slot);
int file_exists(const char *path);
void slot_path(int slot, char *out, size_t out_size);
void slot_path(int slot, char *out, size_t out_size);
int  file_exists(const char *path);
int  save_slot_info(int slot, SaveSlotInfo *info);
int  is_slot_occupied(int slot);
int  confirm_overwrite(int slot);


#endif