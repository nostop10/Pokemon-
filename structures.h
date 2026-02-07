#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- CONSTANTES ---

#define MAX_NAME 50
#define MAX_MOVES 4
#define MAX_ITEMS 99
#define MAX_TEAM 6 // Classiquement 6, le doc ne précise pas mais c'est une limite logique.

// --- STRUCTURES ---

// 1. Structure pour une Attaque (Move)
typedef struct {
    char name[20];
    int damage;       // Dégâts de base (0 si c'est un buff)
    int stat_boost;   // La stat à augmenter (0 = dégâts, 1 = attaque, 2 = défense, 3 = esquive)
    int boost_amount; // De combien on augmente (ex: Grawl donne +1 Attaque)
} Move;

// 2. Structure pour un Supémon
typedef struct {
    char name[20];
    
    // Progression
    int level;
    int xp;
    int next_level_xp;

    // Santé (On utilise float car les dégâts peuvent être décimaux avant arrondi, 
    // mais on affichera souvent des entiers)
    float hp;
    float max_hp;

    // Stats Combat (Actuelles) & Stats Base (Reset au début du combat)
    float attack;
    float base_attack;
    
    float defense;
    float base_defense;
    
    float evasion;
    float base_evasion;
    
    float accuracy;
    float base_accuracy;
    
    float speed; // La vitesse ne semble pas baisser, mais on la garde pour cohérence

    Move moves[MAX_MOVES]; // Liste des attaques disponibles
} Supemon;

// 3. Structure pour un Objet (Item)
typedef struct {
    char name[20];
    int buy_price;
    int sell_price;
    int heal_amount;   // +HP (0 si ce n'est pas une potion)
    int level_boost;   // +Level (1 si Rare Candy, 0 sinon)
} Item;

// 4. Structure pour le Joueur (Player)
typedef struct {
    char name[MAX_NAME];
    Supemon team[MAX_TEAM];
    int team_count;
    int active_supemon_index; // Index du Supémon actuellement en combat
    int money; // Supcoins
    
    // Inventaire : On stockera l'ID de l'objet et la quantité
    // Pour faire simple, on peut avoir une liste d'objets directs si on ne gère pas trop de types
    Item inventory[MAX_ITEMS]; 
    int inventory_count;
} Player;

// --- PROTOTYPES DES FONCTIONS D'INITIALISATION ---
// (On va les coder dans l'étape suivante)
void init_move(Move *m, char *name, int damage, int stat_boost, int boost_amount);
Supemon create_supemon(char *name, int level, float max_hp, float attack, float defense,
                       float evasion, float accuracy, float speed, Move m1, Move m2);

#endif