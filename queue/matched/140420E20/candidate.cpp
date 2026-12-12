struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[138];
    bool timerActive;
};
void VisitPlayer(); // 0x1404205C0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140420E20
bool sub_0000000140420E20(Game*, Quest* quest)
{
    if (quest->state == 4) {
        quest->flags = 0;
        quest->lastState = 5;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
    quest->timerActive = false;
    return true;
}
