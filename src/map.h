#ifndef MAP_H
#define MAP_H

#define STAMINA_JOURNEY_MIN 10          //Минимальный показатель в расчетах выносливости для путешествия
#define BASE_REWARD_MULTIPLIER 3
#define T_chance 5
#define C_chance 5
#define rand_gen_max 100
#define rand_gen_min 0
#define MAX_FLOORS 10                   //Количество этажей    
#define fly_range 4
#define max_flight_range 100
#define Effect_chance 5
#define MAX_ENTITIES 50                 //Важно, на уровне башня лимит очень быстро заполняется, надо что-то с этим придумать 

#include "entities.h"


typedef struct GameState GameState;
typedef struct Player Player; 
typedef struct Level Level;



typedef enum {
    DIR_NONE = 0,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_COUNT
} Direction;


static inline Direction dir_from_key(char c) {
    switch (c) {
        case 'w': return DIR_UP;
        case 's': return DIR_DOWN;
        case 'd': return DIR_RIGHT;
        case 'a': return DIR_LEFT;
        default: return DIR_NONE;
    }
}

static inline Direction dir_from_fan(char c) {
    switch (c) {
        case '^': return DIR_UP;
        case 'v': return DIR_DOWN;
        case '>': return DIR_RIGHT;
        case '<': return DIR_LEFT;
        default: return DIR_NONE;
    }
}

typedef struct Level{
    char **mapLocation;
    int width, height;
    int floor_number;
    int max_floor;

    Entity *entities;
    int entity_count;
} Level;


//Информация о карте
typedef struct {
    int size_x;
    int size_y;
    int size_z;
    char map_name[100]; //Временно для тестов!!!!!
} MapInfo;

extern Level Level_tower;
static const int DIR_DX[DIR_COUNT] = { 0, 0, 0, -1, 1 };
static const int DIR_DY[DIR_COUNT] = { 0, -1, 1, 0, 0 };

void interact_with_entity(Level *Level_tower, Player *Nikra, Entity *e);
int generate_map(Level *Level_tower, Player *Nikra);
void render_map(Level *Level_tower, Player *Nikra);
int move_check(Level *Level_tower, Direction dir, Player *Nikra);
int check_stairs(Level *level, Player *Nikra, GameState *game);
int fan_direction(char c, int *dx, int *dy);
int apply_fan(Level *level, Player *Nikra);
void begin_journey(Level *Level_tower, Player *Nikra, GameState *game);
void read_map(void);
int map_decoder(const char *encoded, char *decoded, int cap);
int processes_adventure(GameState *game, Level *Level_tower, Player *Nikra, char *line);
int input_adventure(GameState *game, Level *Level_tower, Player *Nikra, char *line);
void start_floor_timer(Player *Nikra);
void stop_floor_timer(Player *Nikra);


#endif