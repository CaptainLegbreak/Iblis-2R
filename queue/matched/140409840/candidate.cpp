struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[21];
    bool timerActive;
};
void VisitPlayer(); // 0x140408E30
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140409840
bool sub_0000000140409840(Game*, Quest* quest)
{
    if (quest->state == 4) {
        quest->flags = 0;
        quest->lastState = 3;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
    quest->timerActive = false;
    return true;
}
