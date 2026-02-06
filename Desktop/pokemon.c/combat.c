#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "combat.h"
#include "init.h"
#include "structures.h"

// --- UTILITAIRES ---

int random_int(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Nettoie l'entrée clavier (idem que game.c)
void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Arrondi aléatoire : 50% up, 50% down
int random_round(float value) {
    if (value < 0) return 0;
    int integer_part = (int)value;
    float decimal_part = value - integer_part;
    
    if (decimal_part == 0.0) return integer_part;
    
    // 50% de chance d'arrondir au supérieur
    if (rand() % 2 == 0) return integer_part + 1;
    else return integer_part;
}

// --- LOGIQUE DE COMBAT ---

// Affiche l'état actuel du combat
void display_battle_state(Supemon *p_sup, Supemon *enemy) {
    printf("\n----------------------------------------\n");
    printf("  %s (Ennemi)      Lvl %d\n", enemy->name, enemy->level);
    printf("  HP: %.0f / %.0f\n\n", enemy->hp, enemy->max_hp);
    
    printf("  %s (Vous)        Lvl %d\n", p_sup->name, p_sup->level);
    printf("  HP: %.0f / %.0f\n", p_sup->hp, p_sup->max_hp);
    printf("----------------------------------------\n");
}

// Génération de l'ennemi (déjà vu, mais je le remets pour que le fichier soit complet)
Supemon generate_enemy(int player_level) {
    // ... (Copie la fonction generate_enemy de l'étape précédente ici) ...
    // Pour gagner de la place, je suppose que tu l'as déjà. 
    // Si tu veux être sûr, copie celle de l'étape 4.2 ici.
    
    // CODE RACCOURCI POUR L'EXEMPLE (Copie la version complète de l'étape précédente) :
    int type = random_int(1, 3);
    float base_hp, base_atk, base_def, base_eva, base_acc, base_spd;
    char name[20];
    if (type == 1) { strcpy(name, "Wild Supmander"); base_hp=10; base_atk=1; base_def=1; base_eva=1; base_acc=2; base_spd=1; }
    else if (type == 2) { strcpy(name, "Wild Supasaur"); base_hp=9; base_atk=1; base_def=1; base_eva=3; base_acc=2; base_spd=2; }
    else { strcpy(name, "Wild Supirtle"); base_hp=11; base_atk=1; base_def=2; base_eva=2; base_acc=1; base_spd=2; }
    
    Supemon enemy;
    strcpy(enemy.name, name); enemy.level = player_level; enemy.xp = 0;
    enemy.max_hp = base_hp * player_level; enemy.hp = enemy.max_hp;
    enemy.base_attack = base_atk * player_level; enemy.attack = enemy.base_attack;
    enemy.base_defense = base_def * player_level; enemy.defense = enemy.base_defense;
    enemy.base_evasion = base_eva * player_level; enemy.evasion = enemy.base_evasion;
    enemy.base_accuracy = base_acc * player_level; enemy.accuracy = enemy.base_accuracy;
    enemy.speed = base_spd * player_level;
    enemy.moves[0] = create_move("Scratch", 3, STAT_NONE, 0);
    enemy.moves[1] = create_move("Pound", 2, STAT_NONE, 0);
    return enemy;
}

// --- BOUCLE DE COMBAT PRINCIPALE ---

void start_wild_battle(Player *p) {
    printf("\n=== COMBAT ENGAGE ===\n");
    
    // Récupérer le Supémon actif
    Supemon *player_sup = &p->team[p->active_supemon_index];
    if (player_sup->hp <= 0) {
        printf("Votre %s est K.O. ! Allez au Centre.\n", player_sup->name);
        return;
    }

    // Générer l'ennemi
    Supemon enemy = generate_enemy(player_sup->level);
    int battle_over = 0;
    int turn = 1; 

    // Qui commence ?
    if (enemy.speed > player_sup->speed) turn = 0;
    else turn = 1; 

    while (!battle_over) {
        display_battle_state(player_sup, &enemy);

        if (turn == 1) { // --- TOUR DU JOUEUR ---
            printf("\nQue faire ?\n");
            printf("1. Attaquer\n2. Changer de Supemon\n3. Utiliser Objet\n4. Fuir\n5. Capturer\n");
            printf("Choix : ");
            int action;
            scanf("%d", &action);
            clear_buffer();

            if (action == 1) { // ATTAQUE
                Move selected_move = player_sup->moves[0]; 
                printf(">> %s utilise %s !\n", player_sup->name, selected_move.name);
                
                float hit_chance = (player_sup->accuracy) / (player_sup->accuracy + enemy.evasion) + 0.1;
                if (hit_chance > 0.9) hit_chance = 0.9;
                
                if ((rand() % 100) / 100.0 < hit_chance) {
                    if (selected_move.damage > 0) {
                        float damage_raw = (player_sup->attack * selected_move.damage) / enemy.defense;
                        int damage_final = random_round(damage_raw);
                        enemy.hp -= damage_final;
                        printf(">> CA TOUCHE ! (-%d HP)\n", damage_final);
                    } else {
                        printf(">> Attaque speciale (Buff non implemente).\n");
                    }
                } else {
                    printf(">> RATE !\n");
                }
            } 
            else if (action == 2) { // CHANGER DE SUPEMON
                if (p->team_count > 1) {
                    printf("Vos Supemons :\n");
                    for (int i = 0; i < p->team_count; i++) {
                        printf("%d. %s (HP: %.0f)\n", i+1, p->team[i].name, p->team[i].hp);
                    }
                    int new_idx;
                    printf("Choisissez : ");
                    scanf("%d", &new_idx);
                    clear_buffer();
                    new_idx--; 

                    if (new_idx >= 0 && new_idx < p->team_count && new_idx != p->active_supemon_index) {
                        p->active_supemon_index = new_idx;
                        player_sup = &p->team[p->active_supemon_index];
                        printf(">> Allez %s !\n", player_sup->name);
                    } else {
                        printf(">> Choix invalide.\n");
                    }
                } else {
                    printf(">> Vous n'avez pas d'autre Supemon !\n");
                }
            }
            else if (action == 3) { // UTILISER OBJET
                if (p->inventory_count > 0) {
                    printf("Inventaire :\n");
                    for (int i = 0; i < p->inventory_count; i++) {
                        printf("%d. %s\n", i+1, p->inventory[i].name);
                    }
                    int item_choice;
                    printf("Choisir objet : ");
                    scanf("%d", &item_choice);
                    clear_buffer();
                    item_choice--;

                    if (item_choice >= 0 && item_choice < p->inventory_count) {
                        Item used_item = p->inventory[item_choice];
                        if (used_item.heal_amount > 0) {
                            player_sup->hp += used_item.heal_amount;
                            if (player_sup->hp > player_sup->max_hp) player_sup->hp = player_sup->max_hp;
                            printf(">> %s utilise %s. (+%d HP)\n", player_sup->name, used_item.name, used_item.heal_amount);
                            for (int i = item_choice; i < p->inventory_count - 1; i++) {
                                p->inventory[i] = p->inventory[i+1];
                            }
                            p->inventory_count--;
                        }
                    }
                } else {
                    printf(">> Votre inventaire est vide !\n");
                }
            }
            else if (action == 4) { // FUIR
                float run_chance = player_sup->speed / (player_sup->speed + enemy.speed);
                if ((rand() % 100) / 100.0 < run_chance) {
                    printf(">> Vous avez fui !\n");
                    battle_over = 1; 
                    continue;
                } else {
                    printf(">> La fuite a echoue !\n");
                }
            }
            else if (action == 5) { // CAPTURER
                float hp_percent = (enemy.max_hp - enemy.hp) / enemy.max_hp;
                float capture_chance = hp_percent - 0.5; 
                printf(">> Lancez une SupemonBall... Chance: %.0f %%\n", capture_chance * 100);
                
                if (capture_chance <= 0) {
                    printf(">> L'ennemi est trop fort pour etre capture !\n");
                } else if ((rand() % 100) / 100.0 < capture_chance) {
                    printf(">> CAPTURE REUSSIE ! Vous avez attrape %s !\n", enemy.name);
                    if (p->team_count < MAX_TEAM) {
                        p->team[p->team_count] = enemy;
                        p->team_count++;
                    } else {
                        printf(">> Equipe pleine ! %s a ete envoye au PC.\n", enemy.name);
                    }
                    battle_over = 1;
                    continue;
                } else {
                    printf(">> RATE !\n");
                }
            }
            else {
                printf(">> Action non reconnue.\n");
                continue;
            }
            
            // Vérifier mort ennemi (Victoire)
            if (enemy.hp <= 0) {
                printf("\n=== VICTOIRE ===\n");
                int reward_money = random_int(100, 500);
                int reward_xp = random_int(100, 500) * enemy.level;
                printf("Vous gagnez %d Supcoins et %d XP !\n", reward_money, reward_xp);
                p->money += reward_money;
                player_sup->xp += reward_xp; 
                
                if (player_sup->xp >= player_sup->next_level_xp) {
                    printf(">> LEVEL UP ! %s passe au niveau %d !\n", player_sup->name, player_sup->level + 1);
                    player_sup->level++;
                    player_sup->max_hp *= 1.3;
                    player_sup->hp = player_sup->max_hp;
                    player_sup->base_attack *= 1.3;
                    player_sup->attack = player_sup->base_attack;
                    player_sup->base_defense *= 1.3;
                    player_sup->defense = player_sup->base_defense;
                    player_sup->base_evasion *= 1.3;
                    player_sup->evasion = player_sup->base_evasion;
                    player_sup->base_accuracy *= 1.3;
                    player_sup->accuracy = player_sup->base_accuracy;
                    player_sup->speed *= 1.3;
                    player_sup->next_level_xp += 1000;
                }

                battle_over = 1;
            }

        } else { // --- TOUR ENNEMI ---
            printf(">> Tour de l'ennemi...\n");
            float hit_chance = (enemy.accuracy) / (enemy.accuracy + player_sup->evasion) + 0.1;
            if ((rand() % 100) / 100.0 < hit_chance) {
                float damage_raw = (enemy.attack * 3.0) / player_sup->defense;
                int damage_final = random_round(damage_raw);
                player_sup->hp -= damage_final;
                printf(">> L'ennemi attaque ! Vous perdez %d HP.\n", damage_final);
            } else {
                printf(">> L'ennemi rate son attaque !\n");
            }

            if (player_sup->hp <= 0) {
                printf("\n=== DEFAITE ===\n");
                printf("Votre %s est KO...\n", player_sup->name);
                battle_over = 1;
            }
        }

        // Changer de tour
        turn = !turn;
        if (!battle_over) {
            printf("(Appuyez sur Entree pour continuer...)\n");
            getchar();
        }
    }
    
    printf("Fin du combat.\n(Appuyez sur Entree pour revenir au Hub...)\n");
    getchar();
}