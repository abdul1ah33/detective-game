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

void questLogic(void);
void printObjective(void);

#endif // QUESTS_H_INCLUDED
