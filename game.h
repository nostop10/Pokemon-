#ifndef GAME_H
#define GAME_H

#include "structures.h"

// Affiche le menu principal et renvoie le choix
int show_main_menu();

// Lance une nouvelle partie (Création du joueur)
Player start_new_game();

// Affiche le menu principal "Hub" (Ville)
void main_hub(Player *p);

// Fonction pour afficher le menu hub et retourner le choix
int show_hub_menu();

#endif