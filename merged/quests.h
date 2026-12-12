#ifndef QUESTS_H_INCLUDED
#define QUESTS_H_INCLUDED

typedef struct {
    char *description;
    bool done;
    int currentStep;
    int maxSteps;
} questObjective;

extern questObjective quests[];
extern int activeQuest;
extern int policeCount;
extern int policeCount;
extern int butlerCount;
extern int wifeCount;
extern int bellCount;
extern int millerCount;

void questLogic(void);
void printObjective(void);
void objectInteraction(const char* objectName);

#endif // QUESTS_H_INCLUDED
