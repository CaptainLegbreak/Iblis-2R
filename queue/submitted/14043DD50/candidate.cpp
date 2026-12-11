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
    unsigned char data[7];
    unsigned char pending;
    unsigned char remaining[603];
    void* handler;
};
#pragma pack(pop)
void VisitPlayer(); // 0x14043DB80
void UpdatePlayer(); // 0x14043D940
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// 0x14043DD50
void sub_000000014043DD50(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 255)
        return;
    if (quest->pending == 1) {
        quest->flags = 0;
        quest->lastState = 2;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer);
        volatile Quest* current = quest;
        current->pending = 0;
        quest->handler = nullptr;
        SUNIT_IterateUnitsOfType(current->game, 0, nullptr, UpdatePlayer);
    }
}
