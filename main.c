#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "game.h"
#include <time.h>
#include "save.h"

    int main() {
    // Initialiser l'aléatoire (indispensable pour rand())
    srand(time(NULL));
    int running = 1;

    while (running) {
        // Affiche le menu PRINCIPAL (Pas le menu starter directement)
        int choice = show_main_menu();

        if (choice == 1) {
            // On lance la création du joueur
            Player player = start_new_game();
            
            // Une fois le joueur créé, on lance le HUB (la ville)
            // C'est ça qui empêche le jeu de fermer !
            main_hub(&player); 
        } 
        else if (choice == 2) {
            Player loaded_player;
            if (load_game(&loaded_player)) {
                printf("\n--- PARTIE CHARGEE ---\n");
                printf("Bienvenue %s !\n", loaded_player.name);
                main_hub(&loaded_player);
            } else {
                printf("\n>> Aucune sauvegarde trouvee !\n");
            }
            break;
        }
        else if (choice == 3) {
            printf("\nAu revoir !\n");
            running = 0;
        } 
        else {
            printf("\nChoix invalide. Veuillez entrer 1, 2 ou 3.\n");
        }
    }

    return 0;
}