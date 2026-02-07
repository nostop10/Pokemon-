#include <stdio.h>
#include <stdlib.h>
#include "save.h"

void save_game(Player *p) {
    FILE *f = fopen("save.sup", "wb");
    if (f == NULL) {
        perror("Erreur lors de la sauvegarde");
        return;
    }
    // On écrit tout le bloc de mémoire de la structure Player
    fwrite(p, sizeof(Player), 1, f);
    fclose(f);
    printf("Partie sauvergardee avec succes !\n");
}

int load_game(Player *p) {
    FILE *f = fopen("save.sup", "rb");
    if (f == NULL) {
        return 0; // Pas de fichier sauvegarde
    }
    // On lit le fichier et on remplit la structure
    fread(p, sizeof(Player), 1, f);
    fclose(f);
    return 1;
}