#include<GL/glut.h>
#include<math.h>

typedef enum {
    defaultW = 0,
    policeCloseup = 1,
    butlerCloseup = 2,
    wifeCloseup = 3,
    millerCloseup = 4,
    bellCloseup = 5,
    defaultA = 6,
    defaultS = 7,
    defaultD = 8
    } cameraMode;

cameraMode status = defaultW;

typedef struct {
    float r, g, b;
} Color;

typedef struct {
    char *description;
    bool done;
    int currentStep;
    int maxSteps;
} questObjective;

questObjective quests[] = {{"Talk to the Chief of Police", false, 0, 1}, {"Examine the office", false, 0, 3},
                           {"Question the suspects in the Dining Room", false, 0, 4}};

int activeQuest = 0;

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

Character player = {
    .x = 0.0f, .z = 0.0f, .yaw = 0.0f,
    .skin  = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 0, .hair  = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 1, .hasJacket = 1, .hasTie = 1, .hasBadge = 0,
    .hat = {0.8f, 0.6f, 0.07f}, .jacket = {0.8f, 0.6f, 0.07f}, .tie = {1.0f, 0.0f ,0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character policeman = {
    .x = 2.0f, .z = -2.0f, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.0f, 0.0, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 0, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 1, .hasJacket = 0, .hasTie = 1, .hasBadge = 1,
    .hat = {0.0f, 0.0f, 1.0f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {1.0f, 0.9f, 0.3f},
};

Character butler = {
    .x = -2.0f, .z = -2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.0f, 0.0f, 0.0f},
    .hasHair = 1, .hair = {0.5f, 0.5f, 0.5f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 0, .hasJacket = 1, .hasTie = 1, .hasBadge = 0,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.7f, 0.0f, 0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character wife = {
    .x = -2.0f, .z = 2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.8f, 0.25f, 0.75f}, .pants = {0.4f, 0.05f, 0.75f},
    .hasHair = 1, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.7f, 0.45f, 0.9f},
    .hairStyle = 1, .hasHat = 1, .hasJacket = 0, .hasTie = 0, .hasBadge = 1,
    .hat = {0.8f, 0.25f, 0.75f}, .jacket = {0.0f, 0.0f, 0.0f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {0.8f, 0.8f, 0.8f},
};

Character miller = {
    .x = 2.0f, .z = 2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {1.0f, 1.0f, 1.0f}, .pants = {0.8f, 0.8f, 0.8f},
    .hasHair = 1, .hair = {0.0f, 0.0f, 0.0f}, .shoes = {0.0f, 0.0f, 0.0f},
    .hairStyle = 0, .hasHat = 0, .hasJacket = 1, .hasTie = 0, .hasBadge = 1,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {0.8f, 0.8f, 0.8f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {1.0f, 1.0f, 1.0f},
};

Character bell = {
    .x = 6.0f, .z = 2.0, .yaw = 0.0f,
    .skin = {0.95f, 0.78f, 0.62f}, .shirt = {0.7f, 0.0f, 0.0f}, .pants = {1.0f, 0.75f, 0.4f},
    .hasHair = 1, .hair = {0.3f, 0.2f, 0.0f}, .shoes = {0.7f, 0.0f, 0.0f},
    .hairStyle = 1, .hasHat = 0, .hasJacket = 1, .hasTie = 0, .hasBadge = 0,
    .hat = {0.0f, 0.0f, 0.0f}, .jacket = {1.0f, 0.75f, 0.4f}, .tie = {0.0f, 0.0f, 0.0f}, .badge = {0.0f, 0.0f, 0.0f},
};

Character chars[] = {policeman, butler, wife, miller, bell};
char* inventory[10] = {};
char* policeDialogue1[] = {"Hello, Mr Detective. We are very glad you arrived.", "This is the situation so far:",
                            "A businessman named Mr Smith had invited two of his co-workers - Mr Miller and Ms Bell - to a meeting over dinner.",
                            "After dinner, he had gone to retrieve something from his office, when the lights went out.",
                            "We found a servant who had died of poisoning near the electricity breaker.",
                            "We suspect someone had bribed her to cut the power then wanted to silence her for good.",
                            "Not too long afterwards, the backup generators started up.",
                            "This was followed by the sound of Mr Smith's office window breaking.",
                            "But, by the time the butler made it into the office, all he found was his dead employer.",
                            "We have narrowed down the suspects to these four:", "The two guests, the butler, and Mr Smith's wife.",
                            "You can go ahead and start investigating the scene of the crime.",
                            "Then you can question the suspects. They are all waiting for you in the dining room."}; //13 lines

char* butlerDialogue[] = {"Butler Albert: Hello, I am the Smiths' butler, Albert.", "Detective: Where were you around the time the crime took place?",
                          "Butler Albert: As you may already know, our two guests were invited for dinner.",
                          "Butler Albert: After the kitchen staff were done cleaning up, I sent them home.",
                          "Butler Albert: I was checking on everything one last time when the power cut out.",
                          "Butler Albert: I didn't think much of it, as that has been happening often as of late, with the nearby renovations.",
                          "Butler Albert: And it's usually at most a few minutes before the backup generators start up.",
                          "Butler Albert: So, I carried on with my inspections, using my phone's flashlight.",
                          "Butler Albert: Then I heard the sound of glass breaking, and I rushed to check each room to find the source.",
                          "Butler Albert: By the time I arrived at the office, it was only Mr Smith's body there.",
                          "Detective: I was told the power issue was caused by a servant?",
                          "Butler Albert: I have no comment, as the police were the first to enter the storage room and find her.",
                          "Detective: I heard from the Chief you were wearing gloves?", "Butler Albert: Yes, I always have them on for sanitary purposes.",
                          "Butler Albert: After all, it is a butler's job to look after his employers' household affairs.",
                          "Detective: Do you know if Mr Smith had anyone who would want him gone?",
                          "Butler Albert: I do not know much about his work, but I can tell you he had always been a generous man.",
                          "*He seems to hesitate at the word generous, a memory flashing briefly in his expression.*",
                          "*But he caught himself, straightening his posture, steeling his emotions, and continued.*",
                          "Butler Albert: The last thing he would do every day was to feed the seven cats that live near the gates.",
                          "Butler Albert: His day would only end after he had found all seven of them.",
                          "Detective: And do you suspect anyone?", "Butler Albert: I cannot claim to know the two guests enough to judge either of them.",
                          "Butler Albert: All I can tell you is that Mr Smith asked me to keep a close eye on them.",
                          "Butler Albert: And to tell him if either of them showed any strange or nervous reactions.",
                          "Detective: What about Mrs Smith?", "Butler Albert: I would never speak ill of someone I work for."}; //27 lines

char* butlerDialogue2[] = {"Detective: I am so sorry about your son.", "*The Butler seems briefly surprised before he offers a sad smile.*",
                          "Butler Albert: Thank you. Losing a child is...the most painful thing a parent can go through.",
                          "Butler Albert: Mr Smith offered the appropriate compensation,",
                          "Butler Albert: But nothing could ever make up for the life and presence of a precious person.",
                          "Butler Albert: I...hold no resentment for Mr Smith, though.",
                          "Butler Albert: Some unfortunate accidents can't be prevented, no matter how much you focus on safety and security."};

char* wifeDialogue[] = {"Detective: Where were you around the time the crime took place?",
                        "Mrs Smith: I was taking a walk in the backyard garden, tending to the flowers.",
                        "Mrs Smith: I don't much like being around when my husband is having a business meeting.",
                        "Mrs Smith: It was our butler, Albert, who fetched me in a panic after having found my husband.",
                        "Detective: I heard it was one of your servants who cut the electricity?",
                        "Mrs Smith: Yes. Poor girl had taken on this job out of desperation.",
                        "Mrs Smith: She was on a tight deadline to help her parents pay off their debt.",
                        "Mrs Smith: Though I never thought she would even accept a bribe for it.",
                        "Mrs Smith: I guess a human forced into a corner wouldn't care for morality when fighting back.",
                        "Detective: I was told you were wearing gloves tonight?", "Mrs Smith: I usually do, I like to fit them with my outfits.",
                        "Detective: I noticed you aren't wearing a wedding ring. Could such a rich man not afford one to your liking?",
                        "*She clenches her hands together, her eyes lowering to them as her expression turns melancholic.*",
                        "Mrs Smith: Not at all. I...", "Mrs Smith: Our marriage was arranged against my will.",
                        "Detective: Did he not treat you well?", "*She takes a bit too long to think before giving an answer.*", "Mrs Smith: He did.",
                        "Mrs Smith: And, every morning, he would make sure that the very first thing he always did",
                        "Mrs Smith: Was to list four things that made him happy, and I was always one of those four.",
                        "*Her voice carried a hint of bitterness as she said the last part.*",
                        "Mrs Smith: This seemed to be such an important thing for him. Though I never understood it.",
                        "*She startles, quickly trying to explain her thoughts a bit more.*",
                        "Mrs Smith: But still, I grew to respect him over the years.",
                        "Mrs Smith: It is mostly out of resentment towards my own parents that I can't bring myself to wear the ring.",
                        "Detective: Do you know if he had anyone who would want him gone?",
                        "Mrs Smith: He never shared much with me about his work, and I never cared enough about it to ask.",
                        "Detective: Do you suspect anyone?",
                        "Mrs Smith: Albert has been loyally at my husband's side since the very beginning, despite what happened to his son.",
                        "Mrs Smith: Even though any resentment he would hold would be completely justified.",
                        "Mrs Smith: The other two though, my husband seemed quite wary around both.",
                        "Detective: What happened to the butler's son?",
                        "Mrs Smith: He lost his life while working in one of my husband's more dangerous factories.",
                        "Mrs Smith: It was awful, and I felt even worse every time I noticed the sadness in Albert's every move."}; //34 lines

char* bellDialogue[] = {"Detective: Hello. You are Ms Bell, right? Mr Smith's co-worker.",
                        "Ms Bell: Uhm...Yes. Hello.", "Detective: Where were you when the lights were out?",
                        "Ms Bell: Well, after dinner, Mr Smith said he had some business-related things to discuss with us.",
                        "Ms Bell: And that he was going to retrieve some documents from his office so we could begin.",
                        "*She starts fidgeting with her hands, glancing at her co-worker nearby before quickly looking away.*",
                        "Ms Bell: I hadn't interacted much with Mr Miller prior to this, so it felt a bit awkward.",
                        "Ms Bell: Having to just wait there with nothing to talk about.",
                        "Ms Bell: So I was quite thankful when he said he was going to the balcony for a smoke.",
                        "Ms Bell: I just pulled out a book I have been reading recently, then the lights went out.",
                        "Ms Bell: The butler walked out of the kitchen to get his phone and told me this was normal.",
                        "Ms Bell: So, I kept on reading while waiting for Mr Smith to come back.",
                        "Ms Bell: That's when I heard the window, then saw the butler coming back quickly to check the source of the sound.",
                        "Ms Bell: After that, he went looking for Mrs Smith, I assume to check if she had also been hurt.",
                        "Detective: Have you interacted with the other two before?", "Ms Bell: No. But I remember the butler's son.",
                        "Ms Bell: He was one of the most diligent workers we had before he...",
                        "*She frowns, her voice getting low and tight.*", "Ms Bell: I still remember attending that funeral.",
                        "Ms Bell: The butler was inconsolable. I was surprised to hear he kept working here.",
                        "Ms Bell: It feels unfair, you know. To see people lose everything while others risk nothing and stay on top.",
                        "Detective: Do you know who could want to hurt Mr Smith? Or why?", "Ms Bell: I-I have no idea.",
                        "Ms Bell: He is quite strict, but it's not so terrible that anyone would risk getting arrested.",
                        "Detective: Why had he even invited you and Mr Miller tonight?", "Ms Bell: He didn't specify.",
                        "Ms Bell: He just told us he had some things he wanted to check with the two of us, but he...didn't get to.",
                        "Detective: You do realize this makes you and Mr Miller the primary suspects, right?",
                        "*Her lips quiver as she looks close to tears. When she speaks again, her voice is shaky.*",
                        "Ms Bell: I would never hurt anyone. You have to believe me.",
                        "Ms Bell: Even just the idea that someone...d-died so close to me is terrifying.",
                        "Detective: Do you think it could be Mr Miller?", "Ms Bell: I-I don't know.",
                        "Detective: Then, do you suspect anyone else?", "Ms Bell: I don't know!",
                        "Detective: Alright...how about-", "Ms Bell: I don't know I don't know I DON'T KNOW."}; //37 lines

char* millerDialogue[] = {"Detective: Are you Mr Miller? Mr Smith's co-worker?", "Mr Miller: Yes, I am.",
                          "Detective: Where were you when the lights went out?",
                          "Mr Miller: Mr Smith had gone to retrieve some documents to talk about with Ms Bell and I.",
                          "Mr Miller: I took this chance to go out into the balcony to smoke for a bit.",
                          "Mr Miller: I noticed the lights go out, but didn't think much of it.",
                          "Mr Miller: I remembered Mr Smith mentioning nearby renovations that kept affecting his power line.",
                          "Mr Miller: It was only after I heard the shattering glass that I went in to check out what was going on.",
                          "Detective: Do you know why Mr Smith had invited you and Ms Bell tonight?",
                          "Mr Miller: Your guess is as good as mine.", "Detective: I was told you were wearing gloves?",
                          "Mr Miller: It's a habit, to avoid the compulsive aversion to everything other people have touched too.",
                          "Detective: I see some fresh-looking scratches on your wrist.",
                          "*He takes a look at them before giving an amused chuckle.*",
                          "Mr Miller: That would be my cat's fault. She plays a bit aggressively.",
                          "*The Detective looks over the man's suit, noting how pristine it looked, without much trace of hair or fur.*",
                          "Detective: Do you suspect anyone?", "Mr Miller: Do you want my honest train of thought?", "Detective: Of course.",
                          "Mr Miller: Ms Bell seems too cowardly to do something like this.",
                          "Mr Miller: Or she did and now guilt is gnawing at her.", "Mr Miller: The other two, though, seem way too calm about this.",
                          "Detective: And where do you fit in?", "Mr Miller: Me? I want the killer caught as much as you.",
                          "Mr Miller: After all, we don't know what they want. Any of us could be the next victim."}; //25 lines

int policeCount = 0;
int butlerCount = 0;
int wifeCount = 0;
int bellCount = 0;
int millerCount = 0;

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

void keyboard(unsigned char key, int x, int y)
{
    float step = 0.15f;

    if(key == 27) exit(0); //esc

    if(key == 32)
    {
        switch(status){
        case 1: if(policeCount >= 12)
        {
            status = defaultW;
            policeCount = 0;
            glutPostRedisplay();
            return;
            }
        policeCount++;
        glutPostRedisplay(); break;

        case 2: if(butlerCount >= 26)
        {
            status = defaultW;
            butlerCount = 0;
            glutPostRedisplay();
            return;
        }
        butlerCount++;
        glutPostRedisplay(); break;

        case 3: if(wifeCount >= 33)
        {
            status = defaultW;
            wifeCount = 0;
            glutPostRedisplay();
            return;
        }
        wifeCount++;
        glutPostRedisplay(); break;

        case 4: if(millerCount >= 24)
        {
            status = defaultW;
            millerCount = 0;
            glutPostRedisplay();
            return;
        }
        millerCount++;
        glutPostRedisplay(); break;

        case 5: if(bellCount >= 36)
        {
            status = defaultW;
            bellCount = 0;
            glutPostRedisplay();
            return;
        }
        bellCount++;
        glutPostRedisplay(); break;
    }}

    if(status == 0 || status == 6 || status == 7 || status == 8) {
    switch (key) {
    case 'w': case 'W': player.z -= step; player.yaw = 180.0f; break;
    case 's': case 'S': player.z += step; player.yaw =   0.0f; break;
    case 'a': case 'A': player.x -= step; player.yaw = 270.0f; break;
    case 'd': case 'D': player.x += step; player.yaw =  90.0f; break;
    case 'e': case 'E':
        if (fabsf(player.x - policeman.x) <= 1.5f
            && fabsf(player.z - policeman.z) <= 1.5f) {
            status = policeCloseup;
            }
        else if(fabsf(player.x - butler.x) <= 1.5f
            && fabsf(player.z - butler.z) <= 1.5f) {
            status = butlerCloseup;
            }
        else if(fabsf(player.x - wife.x) <= 1.5f
            && fabsf(player.z - wife.z) <= 1.5f) {
            status = wifeCloseup;
            }
        else if(fabsf(player.x - miller.x) <= 1.5f
            && fabsf(player.z - miller.z) <= 1.5f) {
            status = millerCloseup;
            }
        else if(fabsf(player.x - bell.x) <= 1.5f
            && fabsf(player.z - bell.z) <= 1.5f) {
            status = bellCloseup;
            }
        break;
        }
    }
    else if(status != 0 && key == 'e') status = defaultW;

    glutPostRedisplay();
}

void printSome(char *str, int x, int y, float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for(int i=0; i<strlen(str); i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, str[i]);
}

void drawSquare(float x, float y, float len, float r, float g, float b) //draw a background to make reading text easier
{
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2d(x-10, y-10);
        glVertex2d(x+len, y-10);
        glVertex2d(x+len, y+15);
        glVertex2d(x-10, y+15);
    glEnd();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    switch(status)
    {
        case 0: gluLookAt(player.x, 6.0f, player.z + 6.0f,
                player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f); break;
        case 1: gluLookAt(policeman.x, 1.8f, policeman.z + 2, policeman.x, 1.8f, policeman.z, 0.0f, 1.0f, 0.0f);
                break;
        case 2: gluLookAt(butler.x, 1.8f, butler.z + 2, butler.x, 1.8f, butler.z, 0.0f, 1.0f, 0.0f);
                break;
        case 3: gluLookAt(wife.x, 1.8f, wife.z + 2, wife.x, 1.8f, wife.z, 0.0f, 1.0f, 0.0f);
                break;
        case 4: gluLookAt(miller.x, 1.8f, miller.z + 2, miller.x, 1.8f, miller.z, 0.0f, 1.0f, 0.0f);
                break;
        case 5: gluLookAt(bell.x, 1.8f, bell.z + 2, bell.x, 1.8f, bell.z, 0.0f, 1.0f, 0.0f);
                break;
        case 6: gluLookAt(player.x - 6.0f, 9.0f, player.z, player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f);
                break;
        case 7: gluLookAt(player.x, 9.0f, player.z - 6.0f, player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f);
                break;
        case 8: gluLookAt(player.x + 6.0f, 9.0f, player.z, player.x, 1.2f, player.z, 0.0f, 1.0f, 0.0f);
                break;
    }

    /* ground plane: a huge flat cube */
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 0.0f);   //sit just below y=0
    glScalef(20.0f, 0.1f, 20.0f);        //20×20 wide, 0.1 thick
    glColor3f(0.30f, 0.60f, 0.30f);
    glutSolidCube(1.0);
    glPopMatrix();

    if(status == 0) drawCharacter(&player);
    drawCharacter(&policeman);
    drawCharacter(&butler);
    drawCharacter(&wife);
    drawCharacter(&miller);
    drawCharacter(&bell);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 700, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    for(int i = 0; i < 5; i++) {
        if(fabs(player.x - chars[i].x) <= 1.5
            && fabs(player.z - chars[i].z) <=1.5
            && status == 0)
        {
            drawSquare(320, 50, 120, 0.0f, 0.0f, 0.0f);
            printSome("Press [E] to interact", 320, 50, 1.0, 1.0, 1.0);
        }
    }

    switch(status)
    {
        case 1: if(policeCount > 12) policeCount = 12;
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome("Chief Jones:", 15, 70, 1.0f, 1.0f, 1.0f);
                printSome(policeDialogue1[policeCount], 15, 50, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;
        case 2: if(butlerCount > 26) butlerCount = 26;
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(butlerDialogue[butlerCount], 15, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;
        case 3: if(wifeCount > 33) wifeCount = 33;
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(wifeDialogue[wifeCount], 15, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;
        case 4: if(millerCount > 24) millerCount = 24;
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(millerDialogue[millerCount], 15, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;
        case 5: if(bellCount > 36) bellCount = 36;
                glColor3f(0.0f, 0.0f, 0.0f);
                glBegin(GL_QUADS);
                    glVertex2d(10, 38); glVertex2d(680, 38);
                    glVertex2d(680, 82); glVertex2d(10, 82);
                glEnd();
                printSome(bellDialogue[bellCount], 15, 60, 1.0f, 1.0f, 1.0f);
                drawSquare(220, 22.5, 290, 0.0f, 0.0f, 0.0f);
                printSome("Press [Space] to continue, or [E] to exit interaction", 220, 22, 1.0f, 1.0f, 1.0f);
                break;
    }

    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glutSwapBuffers();
}

void init3D(void)
{
    glClearColor(0.55f, 0.75f, 0.95f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(700, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("character test");

    init3D();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
