#ifndef RENDER_H
#define RENDER_H


typedef struct GameState GameState;
typedef struct Player Player; 
typedef struct Level Level;


void render_hud(GameState *game, Player *Nikra, Level *Level_tower);
void render_map(Level *Level_tower, Player *Nikra);
void render_time_menu();
void render_inventory_menu();
void render_adventure(GameState *game, Level *Level_tower, Player *Nikra);
void render_character_menu(Player *Nikra);
void render_statistics(Player *Nikra);
void render_load_slots_menu(Player *Nikra, GameState *game);
void render_save_slots_menu(Player *Nikra, GameState *game);
void render_save_menu(Player *Nikra, GameState *game);


#endif