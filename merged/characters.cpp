#include"characters.h"
#include<GL/glut.h>
#include<math.h>

/* designing the characters and setting their locations */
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

/* all dialogue that will ever be said over the course of the game, and a flag to advance a quest when the dialogue has been heard for the first time */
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
                            false}; //13 lines of dialogue

Dialogue policeDialogue2 = {policeman,
                            {"Chief Jones: So, have you figured out who the culprit is?"},
                            false}; //1 line of dialogue

Dialogue policeDialogueRight = {policeman,
                                {"Detective: It was Mr Miller.", "Detective: Mr Smith suspected that one of his co-workers was involved in the embezzlement of funds.",
                                "Detective: So, he invited them to try and pinpoint which of them it was, and Mr Miller got worried that he was caught.",
                                "Detective: He found a way to discreetly bribe a servant to cut off the power,",
                                "Detective: secretly poisoning her to make sure she never gets the chance to rat him out.",
                                "Detective: He admitted to having already known about the frequent electricity issues, so he knew no one would suspect a thing.",
                                "Detective: Then he took advantage of Mr Smith being all alone in his office retrieving the documents that incriminate him.",
                                "Detective: He snuck in behind him under the cover of darkness, chocking Mr Smith with his hands, knowing he wouldn't leave fingerprints.",
                                "Detective: Mr Smith fought back, digging his nails into Mr Miller's wrists, but he ultimately lost.",
                                "Detective: The grip on his throat didn't give him the chance to make a loud enough sound to call for help.",
                                "Detective: The lights came back on before Mr Miller could figure out how to unlock the safe.",
                                "Detective: In a panic, he found the nearest heavy thing to him - a kettle left by the Butler earlier in the day -",
                                "Detective: and broke the window in the hopes this would divert the investigation, making us believe the culprit escaped.",
                                "Detective: Then he noticed Mrs Smith's pearl bracelet, which her husband usually carried around,",
                                "Detective: having fallen out of his pocket during the struggle.", "Detective: So, he ripped it, just in case.",
                                "Detective: He had hoped that, if we didn't fall for the window trick,",
                                "Detective: then this bracelet would make us believe that it was left by Mrs Smith in her hurry to escape.",
                                "Detective: He circled back through the balcony before the Butler found out that the office was the source of the noise.",
                                "Chief Jones: Hmmm...Sounds reasonable. We will apprehend him now.", "Chief Jones: Thank you for your help, Detective."},
                                false}; //21 lines of dialogue

Dialogue policeDialogueWrong = {policeman,
                                {"Chief Jones: Hmmm...Are you sure about this?",
                                "Chief Jones: Maybe you should go over the suspects' statements and the objects around the crime scene once more.",
                                "Chief Jones: We don't want to arrest someone innocent, after all."},
                                false}; //3 lines of dialogue

Dialogue butlerDialogue = {butler,
                          {"Butler Albert: Hello, I am the Smiths' butler, Albert.", "Detective: Where were you around the time the crime took place?",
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
                          "Detective: What about Mrs Smith?", "Butler Albert: I would never speak ill of someone I work for.",
                          "Detective: I am so sorry about your son.", "*The Butler seems briefly surprised before he offers a sad smile.*",
                          "Butler Albert: Thank you. Losing a child is...the most painful thing a parent can go through.",
                          "Butler Albert: Mr Smith offered the appropriate compensation,",
                          "Butler Albert: But nothing could ever make up for the life and presence of a precious person.",
                          "Butler Albert: I...hold no resentment for Mr Smith, though.",
                          "Butler Albert: Some unfortunate accidents can't be prevented, no matter how much you focus on safety and security.",
                          "Detective: Thank you for your time."},
                          false}; //35 lines of dialogue -> stop at 27 if condition not met

Dialogue wifeDialogue = {wife,
                        {"Detective: Where were you around the time the crime took place?",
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
                        "Detective: Did he not treat you well?", "*She takes a bit too long to think before giving an answer.*",
                        "Mrs Smith: He did. I even remember him often carrying something of mine around wherever he went.",
                        "Mrs Smith: And, every morning, he would make sure that the very first thing he always did was to list four things that made him happy.",
                        "Mrs Smith: And I was always one of those four.",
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
                        "Mrs Smith: It was awful, and I felt even worse every time I noticed the sadness in Albert's every move."},
                        false}; //34 lines of dialogue

Dialogue millerDialogue = {miller,
                          {"Detective: Are you Mr Miller? Mr Smith's co-worker?", "Mr Miller: Yes, I am.",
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
                          "Mr Miller: After all, we don't know what they want. Any of us could be the next victim."},
                          false}; //25 lines of dialogue

Dialogue bellDialogue = {bell,
                        {"Detective: Hello. You are Ms Bell, right? Mr Smith's co-worker.",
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
                        "Detective: Alright...how about-", "Ms Bell: I don't know I don't know I DON'T KNOW."},
                        false}; //37 lines of dialogue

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
    cubeAt(-0.16f, 1.2f, 0.15f, 0.1f, 0.85f, 0.1f, c->jacket);  //the left and right front flaps
    cubeAt( 0.16f, 1.2f, 0.15f, 0.1f, 0.85f, 0.1f, c->jacket);
    cubeAt( 0.2f, 1.56f, 0.0f, 0.15f, 0.1f, 0.2f, c->jacket);   //the top part between the shoulder and head
    cubeAt(-0.2f, 1.56f, 0.0f, 0.15f, 0.1f, 0.2f, c->jacket);
    cubeAt( 0.0f, 1.2f, -0.15f, 0.4f, 0.85f, 0.01f, c->jacket); //the back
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
