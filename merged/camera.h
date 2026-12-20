#ifndef CAMERA_H
#define CAMERA_H

/*
 * camera.h - where we look at the scene from.
 *
 * There are four modes:
 *   1 = PLAYER : follows the player from above and behind (the game starts in it)
 *   2 = ORBIT  : look at the house at an angle and rotate around it
 *   3 = PLAN   : look straight down
 *   4 = OFFICE : stand inside the office behind the chair, looking at the desk
 *
 * only PLAYER is on now, the other 3 are commented out
 */

// CAM_PLAYER  : above and behind the player (the game starts in it)
enum CameraMode { CAM_PLAYER, CAM_ORBIT, CAM_PLAN, CAM_OFFICE };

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

/* only used by the other camera modes (off for now)
void cameraRotate(float degrees);   // orbit left / right
void cameraTilt(float amount);      // orbit higher / lower
void cameraZoom(float amount);      // move closer / further
void cameraMove(float forward, float right);   // W A S D: slide forward/back, left/right
*/

// Call this right after glLoadIdentity() on the MODELVIEW matrix.
// It calls gluLookAt() with the current camera position.
void cameraApply();

#endif
