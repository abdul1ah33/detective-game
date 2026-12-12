#include"characters.h"
#include<GL/glut.h>
#include<math.h>

Character player = {
    .x = 6.0f, .z = 1.0f, .yaw = 0.0f,
    .skin  = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 0, .hair  = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 1, .hasJacket = 1, .hasTie = 1, .hasBadge = 0,
    .hat = {0.8f, 0.6f, 0.07f}, .jacket = {0.8f, 0.6f, 0.07f}, .tie = {1.0f, 0.0f ,0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character policeman = {
    .x = 9.0f, .z = 0.5f, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.0f, 0.0, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 0, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 1, .hasJacket = 0, .hasTie = 1, .hasBadge = 1,
    .hat = {0.0f, 0.0f, 1.0f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {1.0f, 0.9f, 0.3f},
};

Character butler = {
    .x = 20.5f, .z = 7.5, .yaw = 270.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 1, .hair = {0.5f, 0.5f, 0.5f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 0, .hasJacket = 1, .hasTie = 1, .hasBadge = 0,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.7f, 0.0f, 0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character wife = {
    .x = 15.0f, .z = 7.0f, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.8f, 0.25f, 0.75f}, .pants = {0.4f, 0.05f, 0.75f},
    .hasHair = 1, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.7f, 0.45f, 0.9f},
    .hairStyle = 1, .hasHat = 1, .hasJacket = 0, .hasTie = 0, .hasBadge = 1,
    .hat = {0.8f, 0.25f, 0.75f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {0.8f, 0.8f, 0.8f},
};

Character miller = {
    .x = 3.5f, .z = 8.0f, .yaw = 90.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.8f, 0.8f, 0.8f},
    .hasHair = 1, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 0, .hasJacket = 1, .hasTie = 0, .hasBadge = 1,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {0.8f, 0.8f, 0.8f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {1.0f, 1.0f, 1.0f},
};

Character bell = {
    .x = 8.0f, .z = 7.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.7f, 0.0f, 0.0f}, .pants = {1.0f, 0.75f, 0.4f},
    .hasHair = 1, .hair = {0.3f, 0.2f, 0.0f}, .shoes = {0.7f, 0.0f, 0.0f},
    .hairStyle = 1, .hasHat = 0, .hasJacket = 1, .hasTie = 0, .hasBadge = 0,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {1.0f, 0.75f, 0.4f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character chars[] = {policeman, butler, wife, miller, bell};

Dialogue policeDialogue1 = {policeman,
                           {"Hello, Mr Detective. We are very glad you arrived.", "This is the situation so far:",
                            "A businessman named Mr Smith had invited two of his co-workers - Mr Miller and Ms Bell - to a meeting over dinner.",
                            "After dinner, he had gone to retrieve something from his office, when the lights went out.",
                            "We found a servant who had died of poisoning near the electricity breaker.",
                            "We suspect someone had bribed her to cut the power then wanted to silence her for good.",
                            "Not too long afterwards, the backup generators started up.",
                            "This was followed by the sound of Mr Smith's office window breaking.",
                            "But, by the time the butler made it into the office, all he found was his dead employer.",
                            "We have narrowed down the suspects to these four:", "The two guests, the butler, and Mr Smith's wife.",
                            "You can go ahead and start investigating the scene of the crime.",
                            "Then you can question the suspects. They are all waiting for you in the dining room."},
                            false};

/* some basic functions for quickly drawing shapes */
static void cubeAt(float x, float y, float z,
                   float sx, float sy, float sz, Color col)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glColor3f(col.r, col.g, col.b);
    glutSolidCube(1.0);
    glPopMatrix();
}

static void sphereAt(float x, float y, float z, float radius, Color col)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(col.r, col.g, col.b);
    glutSolidSphere(radius, 20, 20);
    glPopMatrix();
}

static void coneUpAt(float x, float y, float z,
                     float base, float height, Color col)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-90, 1, 0, 0); //rotates the cone from pointing to +z to +y
    glColor3f(col.r, col.g, col.b);
    glutSolidCone(base, height, 16, 16);
    glPopMatrix();
}

static void drawArm(float side, Color col)
{
    glPushMatrix();
    glTranslatef(side * 0.27f, 1.6f, 0.0f);
    glTranslatef(0.0f, -0.4f, 0.0f);
    glScalef(0.1f, 0.8f, 0.3f);
    glColor3f(col.r, col.g, col.b);
    glutSolidCube(1.0);
    glPopMatrix();
}

static void drawLeg(float side, Color col)
{
    glPushMatrix();
    glTranslatef(side * 0.1f, 0.8f, 0.0f);
    glTranslatef(0.0f, -0.35f, 0.0f);
    glScalef(0.2f, 0.7f, 0.2f);
    glColor3f(col.r, col.g, col.b);
    glutSolidCube(1.0);
    glPopMatrix();
}

/* body proportions, assuming a human is 2 units tall: */
/* head (1.6 -> 2.0), body (0.8 -> 1.6), feet (0.0 -> 0.05) */

void drawCharacter(Character *c)
{
    glPushMatrix();
    glTranslatef(c->x, 0.0f, c->z);
    glRotatef(c->yaw, 0.0f, 1.0f, 0.0f);

    /* head */
    sphereAt(0.0f, 1.8f, 0.0f, 0.2f, c->skin);

    /* body */
    cubeAt(0.0f, 1.2f, 0.0f, 0.4f, 0.8f, 0.3f, c->shirt);

     /* arms */
    if(c->hasJacket) //if the character is wearing a jacket, arm color should match it
    {
        drawArm(+1.0f, c->jacket);
        drawArm(-1.0f, c->jacket);
    } else {
        drawArm(+1.0f, c->shirt);
        drawArm(-1.0f, c->shirt);
    }

    /* hands */
    cubeAt(-0.27f, 0.75f, 0.0f, 0.1f, 0.1f, 0.2f, c->skin);
    cubeAt( 0.27f, 0.75f, 0.0f, 0.1f, 0.1f, 0.2f, c->skin);

    /* legs */
    drawLeg(+1.0f, c->pants);
    drawLeg(-1.0f, c->pants);

    /* feet */
    cubeAt(-0.1f, 0.05f, 0.1f, 0.2f, 0.1f, 0.4f, c->shoes);
    cubeAt( 0.1f, 0.05f, 0.1f, 0.2f, 0.1f, 0.4f, c->shoes);

    /* eyes */
    Color eye = {0.0f, 0.0f, 0.0f};
    sphereAt(-0.07f, 1.85f, 0.19f, 0.035f, eye);
    sphereAt( 0.07f, 1.85f, 0.19f, 0.035f, eye);

    /* hair */
    if (c->hasHair) {
        Color hair = c->hair;
        switch (c->hairStyle) {
            case 0:  /* short hair */
                sphereAt(0.0f, 1.87f, -0.04f, 0.21f, hair);
                break;

            case 1:  /* long hair: cap + bangs + side locks */
                sphereAt(0.0f, 1.87f, -0.04f, 0.21f, hair);      /* cap */
                /* side locks hanging down */
                cubeAt(-0.22f, 1.72f, -0.02f, 0.05f, 0.30f, 0.30f, hair);
                cubeAt( 0.22f, 1.72f, -0.02f, 0.05f, 0.30f, 0.30f, hair);
                /* bangs at the front */
                cubeAt(0.00f, 1.95f, 0.21f, 0.30f, 0.06f, 0.04f, hair);
                /* the rest hanging back */
                cubeAt(0.0f, 1.6f, -0.22f, 0.4f, 0.5f, 0.05f, hair);
                break;
        }
    }

    /* hat */
    if(c->hasHat) {
        cubeAt(0.0f, 1.95f, 0.0f, 0.4f, 0.05f, 0.4f, c->hat);  //brim
        cubeAt(0.0f, 2.05f, 0.0f, 0.3f, 0.2f, 0.3f, c->hat);  //top
    }

    /* jacket */
    if(c->hasJacket) {
    cubeAt(-0.16f, 1.2f, 0.15f, 0.1f, 0.85f, 0.1f, c->jacket);
    cubeAt( 0.16f, 1.2f, 0.15f, 0.1f, 0.85f, 0.1f, c->jacket);
    cubeAt( 0.2f, 1.56f, 0.0f, 0.15f, 0.1f, 0.2f, c->jacket);
    cubeAt(-0.2f, 1.56f, 0.0f, 0.15f, 0.1f, 0.2f, c->jacket);
    cubeAt( 0.0f, 1.2f, -0.15f, 0.4f, 0.85f, 0.01f, c->jacket);
    }

    /* tie */
    if(c->hasTie) {
    cubeAt(0.0f, 1.3f, 0.17f, 0.1f, 0.6f, 0.01f, c->tie);   //the tie itself
    cubeAt(0.0f, 1.6f, 0.18f, 0.08f, 0.05f, 0.01f, c->tie); //a tie knot
    }

    /* badge */
    if(c->hasBadge){
        cubeAt(0.1f, 1.5f, 0.2f, 0.07f, 0.07f, 0.01f, c->badge);
    }

    glPopMatrix();
}
