struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved;
    bool active;
    unsigned char unknown;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[4];
    bool ready;
    unsigned char extra[150];
    int phase;
    int remaining;
};
void VisitPlayer(); // 0x140422450
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140422EF0
void sub_0000000140422EF0(Quest* quest)
{
    if (!quest->active || quest->stage == 5 || --quest->remaining || !quest->ready || quest->phase != 2)
        return;
    quest->flags = 0;
    quest->lastState = 3;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
}
