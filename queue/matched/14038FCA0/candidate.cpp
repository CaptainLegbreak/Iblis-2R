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
    unsigned char data[163];
    unsigned char pending;
};
void VisitPlayer(); // 0x14038FAE0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14038FCA0
void sub_000000014038FCA0(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 521)
        return;
    if (!quest->pending) {
        SUNIT_IterateUnitsOfType(quest->game, 0, event->player, VisitPlayer);
        quest->pending = 1;
    }
}
