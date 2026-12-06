#include <GL/glut.h>
#include <cmath>
#include "camera.h"
#include "house.h"

static CameraMode mode = CAM_ORBIT;

static float angle    = 0.0f;   // degrees around the house (0 = standing south, looking north)
static float height   = 14.0f;  // how high the camera is
static float distance = 18.0f;  // how far from the centre of the house

// getter w setter for cameraModes (Orbit, Plan)
void cameraSetMode(CameraMode m) { mode = m; }
CameraMode cameraGetMode()       { return mode; }

void cameraRotate(float degrees) { angle += degrees; }

void cameraTilt(float amount)
{
    height += amount;
    // the following two line are for keeping the camera within a specific range
    if (height < 1.0f)  height = 1.0f;
    if (height > 40.0f) height = 40.0f;
}

void cameraZoom(float amount)
{
    distance += amount;
    // the following two line are for keeping the camera within a specific range
    if (distance < 4.0f)  distance = 4.0f;
    if (distance > 50.0f) distance = 50.0f;
}

void cameraApply()
{
    // we always look at the middle of the house
    float cx = HOUSE_WIDTH / 2;
    float cz = HOUSE_DEPTH / 2;

    if (mode == CAM_PLAN) {
        // Straight down from above.
        // The "up" vector (0,0,-1) means: the top of the screen is -Z el mafrood *_*,
        // mtl3sh mafrood, it worked!!
        // which is the top/plan view
        gluLookAt(cx, 26.0f, cz,     // eye
                  cx, 0.0f,  cz,     // target
                  0,  0,    -1);     // up direction on screen

      //this following part I asked chatgpt for, I tried to think about how to do it
      // but it was beyond my abilities rn, I think I should sleep and leave this weird edits alone
      // y3ni bgd kont momkn a5alyha t move 3ady along x axis msh circular bas kan 3ndy fodol lol
    } else {
        // Orbit: put the eye on a circle around the house.
        float rad = angle * 3.14159265f / 180.0f;
        float ex = cx + distance * sinf(rad);
        float ez = cz + distance * cosf(rad);
        gluLookAt(ex, height, ez,    // eye
                  cx, 0.0f,  cz,     // target
                  0,  1,     0);     // up direction = +Y
    }
}
