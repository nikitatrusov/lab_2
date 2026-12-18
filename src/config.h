#ifndef CONFIG_H
#define CONFIG_H


#define MAX_ITEMS_INGAME 10     //количество предметов в проекте
#define MAX_INV_SIZE 10         //размер инвентаря
#define MAX_ITEM_NAME_LEN 64    //Длина названия предмета
#define MAX_USER_NAME_LEN 64
#define MAX_INV_SIZE 10
#define DIFFICULTY_MULTIPLIER 1.2f
#define SAVE_SLOTS_COUNT 3
#define MAX_ACHIEVEMENTS 10


typedef struct {
    int tree_chance;
    int rock_chance;
    int heal_chance;
    int monster_chance;
    int rare_animal_chance;
} SpawnProfile;


#endif