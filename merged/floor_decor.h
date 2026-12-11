#ifndef FLOOR_DECOR_H
#define FLOOR_DECOR_H

/*
 * floor_decor.h - decorations drawn ON the floors (not the floors themselves).
 *
 * For now: wooden planks (parquet) and checkerboard tiles
 */

// Covers the rectangle (x1, z1) -> (x2, z2) of the floor with wooden planks.
// Usually you pass the corners of a room.
void drawWoodFloor(float x1, float z1, float x2, float z2);

// Covers the rectangle (x1, z1) -> (x2, z2) with square tiles in two
// colours (cream and dark red), like a chess board.
void drawTileFloor(float x1, float z1, float x2, float z2);

#endif
