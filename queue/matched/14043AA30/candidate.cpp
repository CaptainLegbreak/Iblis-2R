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
    unsigned char data[4];
    unsigned char pending;
    unsigned char reserved2[4];
    unsigned char enabled;
    unsigned char waiting;
};
#pragma pack(pop)
void VisitPlayer(); // 0x14043A9B0
void UpdatePlayer(); // 0x14043A8B0
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14043AA30
void sub_000000014043AA30(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) == 253) {
        if (quest->pending != 1)
            return;
        quest->flags = 0;
        quest->lastState = 2;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        volatile Quest* current = quest;
        current->pending = 0;
        SUNIT_IterateUnitsOfType(current->game, 0, nullptr, UpdatePlayer);
    } else if (static_cast<unsigned short>(classId) == 255 && quest->waiting) {
        quest->enabled = 1;
        quest->waiting = 0;
    }
}
