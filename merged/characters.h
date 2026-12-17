#ifndef CHARACTERS_H
#define CHARACTERS_H

typedef struct {
    float r, g, b;
} Color;

typedef struct {
    float x, z;  //where the character is standing
    float yaw;   //which way the character is facing

    Color skin;
    Color shirt;
    Color pants;
    int hasHair;
    Color hair;
    Color shoes;

    int hairStyle;  //0 = short, 1 = long
    int hasHat;
    int hasJacket;
    int hasTie;
    int hasBadge;

    Color hat;
    Color jacket;
    Color tie;
    Color badge;
} Character;

typedef struct {
    Character npc;
    char* lines[40];
    bool heard;
} Dialogue;

/* global variables */
extern Character player;
extern Character policeman;
extern Character butler;
extern Character wife;
extern Character miller;
extern Character bell;
extern Character chars[5];

extern Dialogue policeDialogue1;
extern Dialogue policeDialogue2;
extern Dialogue policeDialogueRight;
extern Dialogue policeDialogueWrong;
extern Dialogue butlerDialogue;
extern Dialogue wifeDialogue;
extern Dialogue millerDialogue;
extern Dialogue bellDialogue;

/* the function the game calls */
void drawCharacter(Character *c);

#endif
