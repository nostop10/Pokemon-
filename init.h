#ifndef INIT_H
#define INIT_H

#include "structures.h"

// Définition des types de buffs pour plus de clarté
#define STAT_NONE 0
#define STAT_ATTACK 1
#define STAT_DEFENSE 2
#define STAT_EVASION 3
#define STAT_ACCURACY 4

// --- FONCTIONS D'INITIALISATION ---

// Crée une attaque
Move create_move(char *name, int damage, int stat_boost_type, int boost_amount);

// Crée un Supémon complet


// Récupère un des 3 Supémons de départ (1 = Supmander, 2 = Supasaur, 3 = Supirtle)
Supemon get_starter(int choice);

// Initialise la liste des objets disponibles dans la boutique (non implémenté encore, juste le prototype)
void init_shop_items(Item shop_items[]); 

#endif