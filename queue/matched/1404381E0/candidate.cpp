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
    unsigned char data[5];
    bool ready;
    unsigned char extra[2];
    bool completed;
    int remaining;
};
void VisitPlayer(); // 0x140437580
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x1404381E0
void sub_00000001404381E0(Quest* quest)
{
    if (--quest->remaining || !quest->active || !quest->ready || quest->stage > 3)
        return;
    quest->completed = true;
    quest->flags = 0;
    quest->lastState = 8;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
}
