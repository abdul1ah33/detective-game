#ifndef FLOOR_DECOR_H
#define FLOOR_DECOR_H

/*
 * floor_decor.h - decorations drawn ON the floors (not the floors themselves).
 *
 * For now: wooden planks (parquet)
 */

// Covers the rectangle (x1, z1) -> (x2, z2) of the floor with wooden planks.
// Usually you pass the corners of a room.
void drawWoodFloor(float x1, float z1, float x2, float z2);

#endif
