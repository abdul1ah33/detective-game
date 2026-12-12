#ifndef OFFICE_H
#define OFFICE_H

/*
 * office.h - the safe and the documents inside it, built from drawBox()
 *
 * Same idea as storage.h: every function takes the CENTRE (x, z) on the
 * floor and a 'turn' in degrees (around the Y axis):
 *   turn =   0 -> front looks +Z (back against a wall on the -Z side)
 *   turn = -90 -> front looks -X (back against a wall on the +X side)
 *   turn =  90 -> front looks +X (back against a wall on the -X side)
 *
 * (where each piece stands is decided in the objects[] table in world.cpp)
 */

// true  = the safe is drawn open (you can see the documents inside)
// false = the safe is drawn closed
// (created in office.cpp)
extern bool safeOpen;

// a black safe: silver plate, handle, keypad, and documents inside
// (a stack of papers, a notebook, and a tied folder on a shelf)
void drawSafe(float x, float z, float turn);

#endif
