struct Game;
struct Unit {
    int type;
    int classId;
};
struct Event {
    void* reserved[2];
    Unit* target;
    Unit* player;
};
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[135];
    unsigned char pending;
    unsigned char gap[35];
    int progress;
    unsigned char remaining[436];
    void* handler;
};
void VisitPlayer(); // 0x140387520
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x1403875A0
void sub_00000001403875A0(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 515)
        return;
    if (quest->pending == 1 && quest->progress < 5) {
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->pending = 0;
        quest->handler = nullptr;
    }
}
