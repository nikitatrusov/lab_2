#include "entities.h"
#include "map.h"


const EntityConfig entity_configs[] = {
    [ENT_NONE]    = { ' ',   0,  0, 0 },
    [ENT_TREE]    = { 'T', 100,  0, 1 },  
    [ENT_ROCK]    = { 'R', 200,  0, 1 },  
    [ENT_HEAL]    = { '+',   1,  0, 1 }, 
    [ENT_MONSTER] = { 'M',  50, 10, 1 }
};


void spawn_entity(Level *level, EntityType type, int x, int y) {
    if (level->entity_count >= MAX_ENTITIES) return;

    const EntityConfig *config = &entity_configs[type];

    Entity *new_entity = &level->entities[level->entity_count];

    new_entity->type = type;
    new_entity->symbol = config->symbol;
    new_entity->health = config->health;
    new_entity->max_health = config->health; // max_health = creation health
    new_entity->attack = config->attack;
    new_entity->drop_item_id = config->drop_item_id;
    new_entity->is_alive = 1;

    new_entity->entityX = x;
    new_entity->entityY = y;

    level->entity_count++;
}
