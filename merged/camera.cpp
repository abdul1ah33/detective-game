#include <GL/glut.h>
#include <cmath>
#include "camera.h"
#include "house.h"
#include "characters.h"   // the player position, for the player camera

static CameraMode mode = CAM_PLAYER;   // the game opens in the player camera
cameraMode status = defaultCam;        // close-up state (see camera.h)

/* --- orbit / plan / office cameras: not used anymore ---
static float angle    = 0.0f;   // degrees around the house (0 = standing south, looking north)
static float height   = 14.0f;  // how high the camera is
static float distance = 18.0f;  // how far from the centre of the house

// the point the orbit and plan views look at (W A S D move it)
// it starts in the middle of the house
static float centerX = HOUSE_WIDTH / 2;
static float centerZ = HOUSE_DEPTH / 2;

// the office view has its own settings, so switching views does not mix them up
static float officeAngle    = 0.0f;   // 0 = standing in front of the desk, looking at the boss chair
static float officeHeight   = 1.7f;   // eye height of a person
static float officeDistance = 3.1f;   // how far from the desk
static float officeX = 15.5f;         // the point the office view looks at:
static float officeZ = 1.65f;         // it starts at the desk (see world.cpp)

// keeps a value between min and max
static float clampValue(float v, float min, float max)
{
    if (v < min) return min;
    if (v > max) return max;
    return v;
}
--- end of orbit / plan / office --- */

// getter w setter for cameraModes (Player, Orbit, Plan, Office)
void cameraSetMode(CameraMode m) { mode = m; }
CameraMode cameraGetMode()       { return mode; }

/* --- orbit / plan / office cameras: not used anymore ---
void cameraRotate(float degrees)
{
    if (mode == CAM_OFFICE) {
        // full circle is fine: cameraApply keeps the eye inside the office
        officeAngle += degrees;
        return;
    }
    angle += degrees;
}

void cameraTilt(float amount)
{
    if (mode == CAM_OFFICE) {
        officeHeight = clampValue(officeHeight + amount * 0.25f, 0.5f, 4.0f);
        return;
    }
    height += amount;
    // the following two line are for keeping the camera within a specific range
    if (height < 1.0f)  height = 1.0f;
    if (height > 40.0f) height = 40.0f;
}

void cameraZoom(float amount)
{
    if (mode == CAM_OFFICE) {
        officeDistance = clampValue(officeDistance + amount * 0.25f, 1.5f, 3.6f);
        return;
    }
    distance += amount;
    // the following two line are for keeping the camera within a specific range
    if (distance < 4.0f)  distance = 4.0f;
    if (distance > 50.0f) distance = 50.0f;
}

// W A S D: slide the point we look at, along the floor.
//   forward = +1 -> W,  -1 -> S
//   right   = +1 -> D,  -1 -> A
// "Forward" means: the direction the camera is facing (flat on the floor).
void cameraMove(float forward, float right)
{
    if (mode == CAM_PLAN) {
        // looking straight down: forward is the top of the screen (-Z), right is +X
        centerX += right * 0.5f;
        centerZ -= forward * 0.5f;
    } else {
        // the eye sits at  center + distance * (sin(angle), cos(angle)),
        // so the camera faces the OPPOSITE way:  forward = (-sin, -cos)
        // and right is that direction turned 90 degrees: right = (cos, -sin)
        float a = (mode == CAM_OFFICE) ? officeAngle : angle;
        float step = (mode == CAM_OFFICE) ? 0.25f : 0.5f;   // smaller steps in the small office view
        float rad = a * 3.14159265f / 180.0f;
        float moveX = (-sinf(rad) * forward + cosf(rad) * right) * step;
        float moveZ = (-cosf(rad) * forward - sinf(rad) * right) * step;

        if (mode == CAM_OFFICE) { officeX += moveX; officeZ += moveZ; }
        else { centerX += moveX; centerZ += moveZ; }
    }

    // don't let the point leave the house (or the office in the office view)
    centerX = clampValue(centerX, 0.0f, HOUSE_WIDTH);
    centerZ = clampValue(centerZ, 0.0f, HOUSE_DEPTH);
    officeX = clampValue(officeX, 10.5f, 20.5f);   // office: x 10 -> 21
    officeZ = clampValue(officeZ, 0.5f, 4.0f);     //         z 0 -> 4.5
}
--- end of orbit / plan / office --- */

void cameraApply()
{
    // case 0 = behind the player, cases 1..5 = close-up of a character
    if (mode == CAM_PLAYER) {
        switch(status)
        {
            case 0: gluLookAt(player.x, 9.0f, player.z + 6.0f,
                    player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f); break;
            case 1: gluLookAt(policeman.x, 1.8f, policeman.z + 2, policeman.x, 1.8f, policeman.z, 0.0f, 1.0f, 0.0f);
                    break;
            case 2: gluLookAt(butler.x - 2, 1.8f, butler.z, butler.x, 1.8f, butler.z, 0.0f, 1.0f, 0.0f);
                    break;
            case 3: gluLookAt(wife.x, 1.8f, wife.z + 2, wife.x, 1.8f, wife.z, 0.0f, 1.0f, 0.0f);
                    break;
            case 4: gluLookAt(miller.x + 2, 1.8f, miller.z, miller.x, 1.8f, miller.z, 0.0f, 1.0f, 0.0f);
                    break;
            case 5: gluLookAt(bell.x, 1.8f, bell.z + 2, bell.x, 1.8f, bell.z, 0.0f, 1.0f, 0.0f);
                    break;
        }
        return;
    }

    /* --- orbit / plan / office cameras: not used anymore ---
    // the point we look at (moved with W A S D)
    float cx = centerX;
    float cz = centerZ;

    if (mode == CAM_OFFICE) {
        // Close view of the office desk: the same circle idea as the orbit
        // view, but around the desk instead of the whole house.
        // It starts at the desk (x = 15.5, z = 1.65) and W A S D move it.
        float dx = officeX, dz = officeZ;
        float rad = officeAngle * 3.14159265f / 180.0f;
        float ex = dx + officeDistance * sinf(rad);
        float ez = dz + officeDistance * cosf(rad);

        // keep the eye INSIDE the office (x 10 -> 21, z 0 -> 4.5), a bit away
        // from the walls, so the camera never ends up behind a wall
        ex = clampValue(ex, 10.3f, 20.7f);
        ez = clampValue(ez, 0.3f, 4.2f);

        gluLookAt(ex, officeHeight, ez,  // eye: on a circle around the point
                  dx, 0.8f,  dz,         // target: the desk top
                  0,  1,     0);         // up direction = +Y

    } else if (mode == CAM_PLAN) {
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
    --- end of orbit / plan / office --- */
}
