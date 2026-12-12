struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;

};
void VisitPlayer(); // 0x140421590
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140421AC0
bool sub_0000000140421AC0(Game*, Quest* quest)
{

        quest->flags = 0;
        quest->lastState = 3;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);

    return true;
}
