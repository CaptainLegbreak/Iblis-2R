struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[19];
    bool timerActive;
    bool started;
};
void VisitPlayer(); // 0x14040F770
void StartPlayer(); // 0x14040FB50
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14040FC00
bool sub_000000014040FC00(Game* game, Quest* quest)
{
    if (!quest->started) {
        quest->started = true;
        SUNIT_IterateUnitsOfType(game, 0, nullptr, StartPlayer);
        return false;
    }
    {
        quest->flags = 0;
        quest->lastState = 4;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
    }
    quest->timerActive = false;
    return true;
}
