struct Game;
struct Unit {
    int type;
    int classId;
};
struct Event {
    void* reserved[2];
    Unit* target;
};
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[20];
    unsigned char pending;
    unsigned char remaining[590];
    void* handler;
};
void VisitPlayer(); // 0x1404318D0

void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140432670
void sub_0000000140432670(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 367)
        return;
    if (quest->pending == 1) {
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->pending = 0;
        quest->handler = nullptr;

    }
}
