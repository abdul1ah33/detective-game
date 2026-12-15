#ifndef QUESTS_H_INCLUDED
#define QUESTS_H_INCLUDED

typedef struct {
    char *description;
    bool done;
    int currentStep;
    int maxSteps;
} questObjective;

typedef struct {
    const char* objectName;
    bool interacted;
    const char** text;
    int lineCount;
} objectInteract;

extern questObjective quests[];
extern int activeQuest;
extern objectInteract interactions[];
extern const char** activeObjectText;
extern int objectLineCount;
extern float textTimer;
extern bool keypadOpen;
extern int gameTimer;

extern int policeCount;
extern int butlerCount;
extern int wifeCount;
extern int bellCount;
extern int millerCount;

void Timer(int value);
void questLogic(void);
void printObjective(void);
void printObject(void);
void objectInteraction(const char* objectName);
void selectCulprit(int btn, int mouseState, int x, int y);

#endif // QUESTS_H_INCLUDED
