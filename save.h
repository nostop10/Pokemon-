#ifndef SAVE_H
#define SAVE_H

#include "structures.h"

// Sauvegarde la partie dans un fichier "save.sup"
void save_game(Player *p);

// Charge la partie depuis le fichier
// Renvoie 1 si succès, 0 si erreur (fichier introuvable)
int load_game(Player *p);

#endif