#ifndef ENTITIES_H
#define ENTITIES_H


typedef enum {
    ENT_NONE = 0,
    ENT_TREE,
    ENT_ROCK,
    ENT_HEAL,
    ENT_MONSTER,
    ENT_RARE_ANIMAL,
} EntityType;


typedef struct Entity {
    EntityType type;
    char symbol;
    int entityX, entityY;
    int health, max_health;
    int attack;
    int armor;
    int drop_item_id;
    int is_alive;
} Entity;


typedef struct {
    char symbol;
    int health;
    int attack;
    int drop_item_id;
} EntityConfig;


struct Level; 
struct Player;

int can_animal_move(struct Level *level, int nx, int ny);
void spawn_entity(struct Level *level, EntityType type, int x, int y);
void animals_escape(struct Level *level, struct Player *Nikra);


#endif