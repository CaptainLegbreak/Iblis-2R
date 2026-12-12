struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[3];
    bool timerActive;
};
void VisitPlayer(); // 0x14043F8B0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14043FF40
bool sub_000000014043FF40(Game*, Quest* quest)
{
    if (quest->lastState != 4) {
        quest->flags = 0;
        quest->lastState = 4;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
    quest->timerActive = false;
    return true;
}
