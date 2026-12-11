struct Game;
struct Event {
    unsigned char reserved[40];
    int oldLevel;
    int unused;
    int newLevel;
};
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[137];
    unsigned char pending;
    unsigned char entering;
    unsigned char entered;
};
void VisitPlayer(); // 0x14038C3A0
void UpdatePlayer(); // 0x14038C0C0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0

// 0x14038CF70
void sub_000000014038CF70(Quest* quest, Event* event)
{
    int level = event->newLevel;
    if (event->oldLevel == 109 && quest->stage == 2) {
        QUESTS_StateDebug(quest, 3);
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
    if (level == 121) {
        if (quest->lastState == 1) {
            quest->flags = 0;
            quest->lastState = 2;
            SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, UpdatePlayer);
            quest->pending = 0;
        }
    } else if (level < 121 || level > 124) {
        return;
    }
    quest->entering = 0;
    quest->entered = 1;
}

