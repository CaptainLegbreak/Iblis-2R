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
    unsigned char data[408];
    unsigned char pending;
    unsigned char remaining[202];
    void* handler;
};
void VisitPlayer(); // 0x14042A0C0

void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14042A140
void sub_000000014042A140(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 265)
        return;
    if (quest->pending == 1) {
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->pending = 0;
        quest->handler = nullptr;

    }
}
