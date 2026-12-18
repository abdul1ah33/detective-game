#ifndef HACK_GAME_H
#define HACK_GAME_H

// Nour's level 2 (Revenge Of The Square) as the laptop hacking mini-game

extern bool laptopHacked;   // turns true only when the player wins
extern bool hackActive;     // true while the mini-game is on screen

bool hackOnIntro();         // to check whether the player is still in the "press enter screen"
void hackTimeUp();          // show the game over screen

void startHackGame();       // call this to start the hack

// main.cpp hands these over while hackActive is true
void hackDisplay();
void hackKeyboard(unsigned char key, int x, int y);
void hackSpecial(int key, int x, int y);

#endif
