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
    unsigned char reserved;
    unsigned char active;
    unsigned char state;
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[175];
    unsigned char pending;
    unsigned char gap[84];
    unsigned char completionPending;
};
void VisitPlayer(); // 0x140388FE0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x140389110
void sub_0000000140389110(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 513)
        return;
    if (quest->pending) {
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->pending = 0;
    }
    if (quest->active && quest->completionPending && quest->lastState < 4) {
        quest->flags = 0;
        quest->lastState = 4;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->completionPending = 0;
    }
}
