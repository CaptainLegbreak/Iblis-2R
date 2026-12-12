struct Game;
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[4];
    bool timerActive;
    bool started;
    bool pending;
};
void VisitPlayer(); // 0x14040C860
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

bool CanStart(Quest*); // 0x14040C6C0

// 0x14040C550
bool sub_000000014040C550(Game*, Quest* quest)
{
    quest->timerActive = false;
    if (!quest->started) {
        if (!CanStart(quest)) {
            quest->pending = true;
            return true;
        }
        volatile Quest* current = quest;
        current->started = true;
        SUNIT_IterateUnitsOfType(current->game, 0, nullptr, VisitPlayer);
    }
    return true;
}
