#ifndef PRIM_FULL_H
#define PRIM_FULL_H

#include "../include/map.h"

/*This header is only useful for the test-final-complexity program
in which I had a problemn when trying to add the two prim headers*/

struct maze prim_bh(struct map my_map);

struct maze prim(struct map my_map);


#endif