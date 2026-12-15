#ifndef OFFICE_H
#define OFFICE_H

/*
 * office.h - the safe (with documents inside) and the filing cabinet,
 *            built from drawBox()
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

// the desk lamp: true = on (E near it switches it)
extern bool lampOn;

// a brass desk lamp on a desk at (x, z), pointing at the top wall (-Z),
// with a weird bronze sculpture in front of it.
// when lampOn, its light + the sculpture's shadow (an 8, the 4th safe number) show on the top wall.
void drawDeskLamp(float x, float z);

// a tall grey metal filing cabinet with 4 drawers (handle + label on each)
void drawFilingCabinet(float x, float z, float turn);

#endif
