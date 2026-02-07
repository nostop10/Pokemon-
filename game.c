#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "init.h"
#include "combat.h"
#include "save.h"
// Fonction pour nettoyer le buffer d'entrée (fixe les bugs de scanf)
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
// --- 1. MENU PRINCIPAL ---
int show_main_menu() {
    int choice;
    printf("\n========================================\n");
    printf("         SUPERMON WORLD CLI            \n");
    printf("========================================\n");
    printf("1. Nouvelle Partie\n");
printf("2. Charger Partie\n");
    printf("3. Quitter\n");
    printf("Choix : ");
    scanf("%d", &choice);
    return choice;
}

// --- 2. NOUVELLE PARTIE ---
Player start_new_game() {
    Player p;
    char name[50];
    int starterChoice;

    printf("\n--- Creation du Professeur ---\n");
    printf("Entrez votre nom : ");
    scanf("%s", name); // Note: %s s'arrête au premier espace. Pour noms composés, on utiliserait fgets.
    strcpy(p.name, name);

    printf("Bienvenue, %s ! Choisissez votre partenaire :\n", p.name);
    printf("1. Supmander\n");
    printf("2. Supasaur\n");
    printf("3. Supirtle\n");
    printf("Choix : ");
    scanf("%d", &starterChoice);

    // Initialisation du joueur
    p.team_count = 1; // On commence avec 1 Supémon
    p.active_supemon_index = 0; // Le premier est actif
    p.money = 0; // On commence sans argent (ou tu peux mettre 500 si tu veux être gentil)
    p.inventory_count = 0; // Pas d'objets au début

    // On récupère le Supémon via la fonction créée dans init.c
    p.team[0] = get_starter(starterChoice);

    printf("\nVous avez recu %s ! Bonne chance !\n", p.team[0].name);
    
    return p;
}

// --- 3. MENU HUB (VILLE) ---
int show_hub_menu() {
    int choice;
    printf("\n--- %s ---\n", "HUB VILLE"); 
    // Note: On pourra afficher le nom du joueur ici plus tard
    printf("1. Aller dans le Sauvage (Combat)\n");
    printf("2. Boutique (Achat/Vente)\n");
    printf("3. Centre Supemon (Soins)\n");
    printf("4. Quitter le jeu\n");
    printf("Choix : ");
    scanf("%d", &choice);
    return choice;
}
// --- CENTRE DE SOIN ---
void visit_center(Player *p) {
    printf("\n--- CENTRE SUPEMON ---\n");
    printf("Soin de votre equipe en cours...\n");
    
    for (int i = 0; i < p->team_count; i++) {
        // C'est cette ligne qui est cruciale !
        p->team[i].hp = p->team[i].max_hp; 
        
        // Reset des stats de combat
        p->team[i].attack = p->team[i].base_attack;
        p->team[i].defense = p->team[i].base_defense;
        p->team[i].evasion = p->team[i].base_evasion;
        p->team[i].accuracy = p->team[i].base_accuracy;
        
        printf("- %s est soigne (HP: %.0f / %.0f)\n", p->team[i].name, p->team[i].hp, p->team[i].max_hp);
    }
    printf("Merci de votre visite !\n");
    printf("(Appuyez sur Entree...)\n");
    getchar();
}

// --- BOUTIQUE (Version Fonctionnelle) ---
void visit_shop(Player *p) {
    printf("\n--- BOUTIQUE ---\n");
    printf("Vos Supcoins : %d\n", p->money);
    printf("1. Acheter Potion (+5 HP) - 100 Coins\n");
    printf("2. Vendre un objet\n");
    printf("3. Quitter le magasin\n");
    
    int choice;
    printf("Action : ");
    scanf("%d", &choice);
    clear_input_buffer();

    if (choice == 1) { // ACHAT
        if (p->money >= 100) {
            p->money -= 100;
            Item potion;
            strcpy(potion.name, "Potion");
            potion.buy_price = 100;
            potion.sell_price = 50;
            potion.heal_amount = 5;
            potion.level_boost = 0;
            
            p->inventory[p->inventory_count] = potion;
            p->inventory_count++;
            printf(">> Potion achetee !\n");
        } else {
            printf(">> Pas assez d'argent !\n");
        }
    }
    else if (choice == 2) { // VENTE
        if (p->inventory_count > 0) {
            printf("--- VENTE ---\n");
            printf("Objets possedes :\n");
            for (int i = 0; i < p->inventory_count; i++) {
                printf("%d. %s (Vente: %d Coins)\n", i+1, p->inventory[i].name, p->inventory[i].sell_price);
            }
            int item_to_sell;
            printf("Vendre quel objet ? (0 pour annuler) ");
            scanf("%d", &item_to_sell);
            clear_input_buffer();
            
            if (item_to_sell > 0 && item_to_sell <= p->inventory_count) {
                item_to_sell--; // index 0-based
                int money_gain = p->inventory[item_to_sell].sell_price;
                printf(">> Vendu %s pour %d Coins.\n", p->inventory[item_to_sell].name, money_gain);
                p->money += money_gain;
                
                // Retirer l'objet (décalage du tableau)
                for (int i = item_to_sell; i < p->inventory_count - 1; i++) {
                    p->inventory[i] = p->inventory[i+1];
                }
                p->inventory_count--;
            }
        } else {
            printf(">> Inventaire vide !\n");
        }
    }
    printf("(Appuyez sur Entree...)\n");
    getchar();
}
// --- 4. BOUCLE PRINCIPALE DU JEU ---
// Dans main_hub
void main_hub(Player *p) {
    int playing = 1;
    while (playing) {
        // ... affichage menu ...
        int choice = show_hub_menu(); // Cette fonction contient un scanf
        
        // IMPORTANT : Appeler la fonction de nettoyage APRES chaque scanf
        clear_input_buffer(); 

        switch (choice) {
            // ... les cases ...
            case 1: // Sauvage
                printf("\n>> Vous partez dans les hautes herbes...\n");
                // On appelle la fonction de combat
                start_wild_battle(p); 
                break;
            
            case 2: // Boutique
            visit_shop(p);
            break;
        
            case 3: // Centre
            visit_center(p);
            break;
            case 4: // Quitter le jeu
                save_game(p); // On sauvegarde
                printf("Au revoir %s !\n", p->name);
                playing = 0;
                break;
            default:
                printf("Choix invalide.\n");
        }
    }
}