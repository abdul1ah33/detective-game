#ifndef CAMERA_H
#define CAMERA_H

/*
 * camera.h - where we look at the scene from.
 *
 * Only the PLAYER camera is used now: it follows the player from above and
 * behind, and switches to a close-up when you talk to a character.
 * (the orbit / plan / office cameras are commented out)
 */

// CAM_PLAYER  : above and behind the player (the game starts in it)
enum CameraMode { CAM_PLAYER /*, CAM_ORBIT, CAM_PLAN, CAM_OFFICE */ };

// close-ups inside the player camera:
// 0 = normal player camera, 1..5 = looking at the character you talk to
typedef enum {
    defaultCam = 0,
    policeCloseup = 1,
    butlerCloseup = 2,
    wifeCloseup = 3,
    millerCloseup = 4,
    bellCloseup = 5
    } cameraMode;

extern cameraMode status;   // created in camera.cpp, changed by the E key in main.cpp

void cameraSetMode(CameraMode mode);
CameraMode cameraGetMode();

// (orbit / plan / office cameras, not used anymore)
// void cameraRotate(float degrees);   // orbit left / right
// void cameraTilt(float amount);      // orbit higher / lower
// void cameraZoom(float amount);      // move closer / further
// void cameraMove(float forward, float right);   // W A S D: slide forward/back, left/right

// Call this right after glLoadIdentity() on the MODELVIEW matrix.
// It calls gluLookAt() with the current camera position.
void cameraApply();

#endif
