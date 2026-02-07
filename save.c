#include <stdio.h>
#include <stdlib.h>
#include "save.h"

void save_game(Player *p) {
    FILE *f = fopen("save.sup", "wb");
    if (f == NULL) {
        perror("Erreur lors de la sauvegarde");
        return;
    }
    fwrite(p, sizeof(Player), 1, f);
    fclose(f);
    printf("Partie sauvergardee avec succes !\n");
}

int load_game(Player *p) {
    FILE *f = fopen("save.sup", "rb");
    if (f == NULL) {
        return 0; 
    }

    fread(p, sizeof(Player), 1, f);
    fclose(f);
    return 1;
}