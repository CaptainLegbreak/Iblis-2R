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
    unsigned char data[19];
    int remaining;
    bool ready;
    bool completed;
};
void VisitPlayer(); // 0x14043C3D0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14043D3A0
void sub_000000014043D3A0(Quest* quest)
{
    if (--quest->remaining || !quest->active || !quest->ready || quest->stage  >= 4)
        return;
    quest->completed = true;
    quest->flags = 0;
    quest->lastState = 6;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
}
