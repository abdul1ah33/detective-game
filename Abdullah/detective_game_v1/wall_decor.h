#ifndef WALL_DECOR_H
#define WALL_DECOR_H

#include "house.h"   // for the Wall struct and the wall size constants

/*
 * wall_decor.h - decorations drawn ON the walls (not the walls themselves). zy diamonds and bricks
 *
 * The walls array lives in house.cpp, so house.cpp passes it in:
 *     drawBricks(walls, NUM_WALLS);
 */

// dark brick lines on the lower part of the walls (floor --> 1 m)
void drawBricks(const Wall walls[], int numWalls);

// gold diamonds on the upper part of the walls
void drawDiamonds(const Wall walls[], int numWalls);

#endif

