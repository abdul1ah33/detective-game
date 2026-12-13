#ifndef CRIME_SCENE_H
#define CRIME_SCENE_H

/*
 * crime_scene.h - things that show a crime happened here.
 *
 *   - the white chalk outline of the victim on the office floor
 *     (the body itself was taken away, only the outline is left)
 *   - a broken window on the office's top wall, with glass on the floor
 *   - a bracelet on the floor next to the chalk outline
 *   - a knife on the kitchen counter with blood drops on and around it
 */

// draws the chalk outline, (x, z) = the centre of the body on the floor
void drawChalkOutline(float x, float z);

// a broken window on a wall whose inside face is at z (a wall along X,
// the room is on its +Z side), with glass pieces on the floor under it.
// x = the middle of the window along the wall.
void drawBrokenWindow(float x, float z);

// a gold bracelet lying on the floor: a ring of small beads,
// (x, z) = the centre of the ring
void drawBracelet(float x, float z);

// a knife lying on top of a kitchen counter, with blood drops on the
// blade and on the counter next to it. (x, z) = the middle of the knife,
// turn = which way it points (0 = the blade points +X)
void drawKnife(float x, float z, float turn);

// (where they are is decided in the objects[] table in world.cpp)

#endif
