#ifndef CRIME_SCENE_H
#define CRIME_SCENE_H

/*
 * crime_scene.h - things that show a crime happened here.
 *
 *   - the white chalk outline of the victim on the office floor
 *     (the body itself was taken away, only the outline is left)
 *   - a broken window on the office's top wall, with glass on the floor
 */

// draws the chalk outline, (x, z) = the centre of the body on the floor
void drawChalkOutline(float x, float z);

// a broken window on a wall whose inside face is at z (a wall along X,
// the room is on its +Z side), with glass pieces on the floor under it.
// x = the middle of the window along the wall.
void drawBrokenWindow(float x, float z);

// (where they are is decided in the objects[] table in world.cpp)

#endif
