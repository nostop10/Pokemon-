#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>



#define MAX_NAME 50
#define MAX_MOVES 4
#define MAX_ITEMS 99
#define MAX_TEAM 6 




typedef struct {
    char name[20];
    int damage;       
    int stat_boost;   
    int boost_amount; 
} Move;

typedef struct {
    char name[20];
    
    int level;
    int xp;
    int next_level_xp;

    
    float hp;
    float max_hp;


    float attack;
    float base_attack;
    
    float defense;
    float base_defense;
    
    float evasion;
    float base_evasion;
    
    float accuracy;
    float base_accuracy;
    
    float speed; 

    Move moves[MAX_MOVES]; 
} Supemon;


typedef struct {
    char name[20];
    int buy_price;
    int sell_price;
    int heal_amount;   
    int level_boost;  
} Item;


typedef struct {
    char name[MAX_NAME];
    Supemon team[MAX_TEAM];
    int team_count;
    int active_supemon_index; 
    int money; 
    
    Item inventory[MAX_ITEMS]; 
    int inventory_count;
} Player;

void init_move(Move *m, char *name, int damage, int stat_boost, int boost_amount);
Supemon create_supemon(char *name, int level, float max_hp, float attack, float defense,
                       float evasion, float accuracy, float speed, Move m1, Move m2);

#endif