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
    unsigned char data[137];
    unsigned char pending;
    unsigned char ready;
    unsigned char completed;

};
void VisitPlayer(); // 0x14038C0C0

void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

void AdvanceQuest(Quest*, Unit*); // 0x14038C1D0

// 0x14038C310
void sub_000000014038C310(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 512)
        return;
    if (quest->pending == 1) {
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->pending = 0;
    }
    if (quest->ready && !quest->completed)
        AdvanceQuest(quest, event->target);
}
