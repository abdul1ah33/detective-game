#ifndef STORAGE_H
#define STORAGE_H

/*
 * storage.h - things in the storage room, built from drawBox()
 *
 * Every function takes the CENTRE (x, z) of the piece on the floor and a
 * 'turn' in degrees (around the Y axis), the same idea as the kitchen:
 *   turn =   0 -> front looks +Z (back against a wall on the -Z side)
 *   turn = -90 -> front looks -X (back against a wall on the +X side)
 *   turn =  90 -> front looks +X (back against a wall on the -X side)
 *
 * (where each piece stands is decided in the objects[] table in world.cpp)
 */

// three taped boxes: two on the floor, one on top in the middle
void drawBoxPyramid(float x, float z, float turn);

// a pile of five boxes of different sizes
void drawBoxPile(float x, float z, float turn);

// one empty box with its four flaps open
void drawOpenBox(float x, float z, float turn);

// the electricity breaker hanging on a wall: grey box, yellow warning sign,
// yellow lever on the right side. (x, z) = the point on the wall's inside face
void drawBreaker(float x, float z, float turn);

// a screwdriver lying on the floor (turn = which way it points)
void drawScrewdriver(float x, float z, float turn);

#endif
