struct Game;
struct Unit {
    int type;
    int classId;
};
struct Event {
    void* reserved[2];
    Unit* target;
};
#pragma pack(push, 1)
struct Quest {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[5];
    unsigned char pending;
    unsigned char deferred;
};
#pragma pack(pop)
void VisitPlayer(); // 0x1404224D0
void UpdatePlayer(); // 0x140422450
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

void IteratePlayers(Quest*, int, int, void (*)(), bool); // 0x140367870

// 0x140422580
void sub_0000000140422580(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 154)
        return;
    if (quest->pending == 1) {
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, UpdatePlayer);
        quest->pending = 0;
    } else if (quest->deferred == 1) {
        quest->flags = 0;
        IteratePlayers(quest, 13, 0, UpdatePlayer, true);
        quest->deferred = 0;
    }
}
