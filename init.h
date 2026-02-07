#ifndef INIT_H
#define INIT_H

#include "structures.h"


#define STAT_NONE 0
#define STAT_ATTACK 1
#define STAT_DEFENSE 2
#define STAT_EVASION 3
#define STAT_ACCURACY 4


Move create_move(char *name, int damage, int stat_boost_type, int boost_amount);

Supemon get_starter(int choice);

void init_shop_items(Item shop_items[]); 

#endif