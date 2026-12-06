#ifndef CRIME_SCENE_H
#define CRIME_SCENE_H

/*
 * crime_scene.h - things that show a crime happened here.
 *
 * For now: the white chalk outline of the victim on the office floor
 * (the body itself was taken away, only the outline is left).
 */

// draws the chalk outline, (x, z) = the centre of the body on the floor
void drawChalkOutline(float x, float z);

// places everything of the crime scene inside the Office
void drawCrimeScene();

#endif
