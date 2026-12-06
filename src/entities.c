#include "entities.h"
#include "map.h"
#include "config.h"
#include "player.h"

#include <stdio.h>
#include <stdlib.h>


const EntityConfig entity_configs[] = {
    [ENT_NONE]          =        { ' ',   0,  0, 0 },
    [ENT_TREE]          =        { 'T', 100,  0, 1 },  
    [ENT_ROCK]          =        { 'R', 200,  0, 1 },  
    [ENT_HEAL]          =        { '+',   1,  0, 1 }, 
    [ENT_MONSTER]       =        { 'M',  50, 10, 1 },
    [ENT_RARE_ANIMAL]   =        { 'A',  10, 0, 0 },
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
    if (Nikra->cur_stamina < 10) {
        snprintf(Nikra->last_event, sizeof(Nikra->last_event), "Вы слишком устали для этого действия!");
        return;
    }
    Nikra->cur_stamina -= 2;

    if (e->type == ENT_TREE || e->type == ENT_ROCK) {
        e->health -= Nikra->attack;
        
        snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                 "Вы ударили %s на %d урона. Осталось прочности: %d", 
                 e->symbol == 'T' ? "дерево" : "камень", Nikra->attack, e->health);

        if (e->health <= 0) {
            e->is_alive = 0; 
            Nikra->stats.total_resources_gathered++;
            
            if (inventory_add_lootitem(&game, e->drop_item_id)) {
                snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                         "Вы разрушили %s и получили: %s!", 
                         e->symbol == 'T' ? "дерево" : "камень", 
                         item_names[e->drop_item_id].name);
            } else {
                snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                         "Вы разрушили %s, но рюкзак полон!", 
                         e->symbol == 'T' ? "дерево" : "камень");
            }
        }
    }

    else if (e->type == ENT_HEAL) {
        e->is_alive = 0; 

        if (Nikra->cur_health < Nikra->max_health) {
            Nikra->cur_health += 20;
            Nikra->stats.total_boosts_gathered++; 
            if (Nikra->cur_health > Nikra->max_health) Nikra->cur_health = Nikra->max_health;
            
            snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                     "Вы собрали аптечку и восстановили здоровье!");
        } else {
            snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                     "Вы собрали аптечку, но здоровье уже полное.");
        }

        Nikra->playerX = e->entityX;
        Nikra->playerY = e->entityY;
    }

    else if (e->type == ENT_MONSTER) {
        int dmg_to_monster = Nikra->attack - (e->attack / 2); 
        if (dmg_to_monster < 1) dmg_to_monster = 1;

        int dmg_to_player = e->attack - (Nikra->armor / 2);
        if (dmg_to_player < 1) dmg_to_player = 1;

        if (dmg_to_monster > Nikra->stats.max_damage_done) {
            Nikra->stats.max_damage_done = dmg_to_monster;
        }

        if (dmg_to_player > Nikra->stats.max_damage_got) {
            Nikra->stats.max_damage_got = dmg_to_player;
        }

        e->health -= dmg_to_monster;
        Nikra->cur_health -= dmg_to_player;

        snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                 "Бой! Вы нанесли %d урона, монстр нанес вам %d.", 
                 dmg_to_monster, dmg_to_player);

        if (e->health <= 0) {
            e->is_alive = 0;
            Nikra->gold += 10;
            Nikra->stats.total_monsters_killed++;
            
            snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                     "Монстр повержен! Вы получили 10 золота.");
        }
    }

    else if (e->type == ENT_RARE_ANIMAL) {
        e->is_alive = 0;
        Nikra->gold += 50;
        Nikra->stats.total_monsters_killed++;
        
        // Выдаем ресурс
        inventory_add_lootitem(&game, e->drop_item_id); 

        snprintf(Nikra->last_event, sizeof(Nikra->last_event), 
                "Вы поймали редкого зверька! Получено 50 золота и ценный ресурс!");
    }
}


int can_animal_move(Level *level, int nx, int ny) {
    if (nx < 0 || nx >= level->width)  return 0;
    if (ny < 0 || ny >= level->height) return 0;
    if (level->mapLocation[ny][nx] == '#') return 0;

    for (int i = 0; i < level->entity_count; i++) {
        if (level->entities[i].is_alive && 
            level->entities[i].entityX == nx && 
            level->entities[i].entityY == ny) {
            return 0; 
        }
    }
    return 1;
}


void animals_escape(Level *level, Player *Nikra) {
    for (int i = 0; i < level->entity_count; i++) {
        Entity *a = &level->entities[i];


        if (a->type != ENT_RARE_ANIMAL || !a->is_alive) continue;


        int dist_x = abs(a->entityX - Nikra->playerX);
        int dist_y = abs(a->entityY - Nikra->playerY);
        

        if (dist_x <= 3 && dist_y <= 3) {
            

            int dx = 0;
            int dy = 0;
            
            if (a->entityX > Nikra->playerX) dx = 1;
            else if (a->entityX < Nikra->playerX) dx = -1;
            
            if (a->entityY > Nikra->playerY) dy = 1;
            else if (a->entityY < Nikra->playerY) dy = -1;


            if (can_animal_move(level, a->entityX + dx, a->entityY) == 1) {
                a->entityX += dx;
            } 
            else if (can_animal_move(level, a->entityX, a->entityY + dy) == 1) {
                a->entityY += dy;
            }
        }
    }
}