#include "entities.h"
#include "map.h"
#include "config.h"
#include "player.h"

#include <stdio.h>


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
    float multiplier = 1.0f + ((level->floor_number - 1) * (DIFFICULTY_MULTIPLIER - 1.0f));

    new_entity->type = type;
    new_entity->symbol = config->symbol;
    new_entity->health = (int)(config->health * multiplier);
    new_entity->max_health = new_entity->health;
    new_entity->attack = (int)(config->attack * multiplier);
    
    new_entity->drop_item_id = config->drop_item_id;
    new_entity->is_alive = 1;
    new_entity->entityX = x;
    new_entity->entityY = y;

    level->entity_count++;
}


void interact_with_entity(Level *level, Player *Nikra, Entity *e) {
    if (Nikra->cur_stamina < 2) {
        printf("Вы слишком устали для этого действия!\n");
        return;
    }
    Nikra->cur_stamina -= 2;

    if (e->type == ENT_TREE || e->type == ENT_ROCK) {
        e->health -= Nikra->attack;
        printf("Вы ударили %s! Осталось прочности: %d\n", e->symbol == 'T' ? "дерево" : "камень", e->health);

        if (e->health <= 0) {
            e->is_alive = 0; 
            printf("Вы разрушили объект!\n");
            
            if (inventory_add_lootitem(&game, e->drop_item_id)) {
            } 
        }
    }


    else if (e->type == ENT_HEAL) {
        e->is_alive = 0; 

        if (Nikra->cur_health < Nikra->max_health) {
            Nikra->cur_health += 20; 
            if (Nikra->cur_health > Nikra->max_health) Nikra->cur_health = Nikra->max_health;
            printf("Вы собрали аптечку и восстановили здоровье!\n");
        } else {
            printf("Вы собрали аптечку, но ваше здоровье уже полное.\n");
        }

        Nikra->playerX = e->entityX;
        Nikra->playerY = e->entityY;
    }


    else if (e->type == ENT_MONSTER) {
        int dmg_to_monster = Nikra->attack - (e->attack / 2); 
        if (dmg_to_monster < 1) dmg_to_monster = 1;

        int dmg_to_player = e->attack - (Nikra->armor / 2);
        if (dmg_to_player < 1) dmg_to_player = 1;

        e->health -= dmg_to_monster;
        Nikra->cur_health -= dmg_to_player;

        printf("Бой! Вы нанесли %d урона, монстр нанес вам %d урона.\n", dmg_to_monster, dmg_to_player);

        if (e->health <= 0) {
            e->is_alive = 0;
            printf("Монстр повержен! Вы получаете 10 золота.\n");
            Nikra->gold += 10;\
        }
    }
}