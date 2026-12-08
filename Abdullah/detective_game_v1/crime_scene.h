#ifndef CRIME_SCENE_H
#define CRIME_SCENE_H

/*
 * crime_scene.h - things that show a crime happened here.
 *
 *   - the white chalk outline of the victim on the office floor
 *     (the body itself was taken away, only the outline is left)
 *   - a broken window on the office's right wall, with glass on the floor
 */

// draws the chalk outline, (x, z) = the centre of the body on the floor
void drawChalkOutline(float x, float z);

// the broken window on the right (east) wall of the office,
// with glass pieces on the floor under it
void drawBrokenWindow();

// places everything of the crime scene inside the Office
void drawCrimeScene();

#endif
