#ifndef CAMERA_H
#define CAMERA_H

/*
 * camera.h - where we look at the scene from.
 *
 * For now there are two modes so you can inspect the building:
 *   1 = ORBIT : look at the house at an angle and rotate around it
 *   2 = PLAN  : look straight down, like the drawing in the notebook
 *
 * Later this file will get a third mode that follows the player
 * (the "camera field of view" box in the drawing).
 */

enum CameraMode { CAM_ORBIT, CAM_PLAN };

void cameraSetMode(CameraMode mode);
CameraMode cameraGetMode();

void cameraRotate(float degrees);   // orbit left / right
void cameraTilt(float amount);      // orbit higher / lower
void cameraZoom(float amount);      // move closer / further

// Call this right after glLoadIdentity() on the MODELVIEW matrix.
// It calls gluLookAt() with the current camera position.
void cameraApply();

#endif
