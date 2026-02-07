#include <stdio.h>
#include <string.h>
#include "init.h"
#include "structures.h"

// --- CRÉATION D'UNE ATTAQUE ---
Move create_move(char *name, int damage, int stat_boost_type, int boost_amount) {
    Move m;
    strcpy(m.name, name);
    m.damage = damage;
    m.stat_boost = stat_boost_type; // 0 = dégâts, 1 = Atk, 2 = Def, 3 = Eva, 4 = Acc
    m.boost_amount = boost_amount;
    return m;
}

// --- CRÉATION D'UN SUPÉMON ---
Supemon create_supemon(char *name, int level, float max_hp, float attack, float defense,
                       float evasion, float accuracy, float speed, Move m1, Move m2) {
    Supemon s;
    
    strcpy(s.name, name);
    s.level = level;
    s.xp = 0;
    
    // XP requis pour passer niveau 2
    s.next_level_xp = 500; 

    s.max_hp = max_hp;
    s.hp = max_hp;

    // Stats Actuelles = Stats de base (au début)
    s.base_attack = attack;
    s.attack = attack;

    s.base_defense = defense;
    s.defense = defense;

    s.base_evasion = evasion;
    s.evasion = evasion;

    s.base_accuracy = accuracy;
    s.accuracy = accuracy;

    s.speed = speed;

    // Assignation des coups
    s.moves[0] = m1;
    s.moves[1] = m2;
    // On initialise le reste des coups à vide
    s.moves[2].name[0] = '\0'; 
    s.moves[3].name[0] = '\0';

    return s;
}

// --- RÉCUPÉRATION DES STARTERS ---
Supemon get_starter(int choice) {
    Supemon empty = {"", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // Pour gestion d'erreur si besoin

    // Définition des attaques communes ou spécifiques
    Move scratch = create_move("Scratch", 3, STAT_NONE, 0);
    Move pound = create_move("Pound", 2, STAT_NONE, 0);
    
    // Attaques de buff
    Move grawl = create_move("Grawl", 0, STAT_ATTACK, 1);
    Move foliage = create_move("Foliage", 0, STAT_EVASION, 1);
    Move shell = create_move("Shell", 0, STAT_DEFENSE, 1);

    switch (choice) {
        case 1: // SUPMANDER
            return create_supemon("Supmander", 1, 10, 1, 1, 1, 2, 1, scratch, grawl);
        
        case 2: // SUPASAUR
            return create_supemon("Supasaur", 1, 9, 1, 1, 3, 2, 2, pound, foliage);
        
        case 3: // SUPIRTLE
            return create_supemon("Supirtle", 1, 11, 1, 2, 2, 1, 2, pound, shell);
        
        default:
            printf("Choix invalide. Supmander attribué par défaut.\n");
            return create_supemon("Supmander", 1, 10, 1, 1, 1, 2, 1, scratch, grawl);
    }
}