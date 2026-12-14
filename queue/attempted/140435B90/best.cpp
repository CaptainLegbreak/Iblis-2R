struct Game;
struct Unit {
    int type;
    int classId;
};
struct Event {
    void* reserved[2];
    Unit* target;
};
struct Quest_140435B90 {
    void* callbacks;                        // 0x00
    Game* game;                             // 0x08
    unsigned char reserved[3];              // 0x10
    unsigned char lastState;                // 0x13
    unsigned char padding[8];               // 0x14
    unsigned char flags;                    // 0x1C
    unsigned char data[5];                  // 0x1D
    unsigned char pending;                  // 0x22
    unsigned char data2[0x3C - 0x23];       // 0x23
    unsigned char bAltState;                // 0x3C
    unsigned char remaining[0x280 - 0x3D];  // 0x3D
    void* handler;                          // 0x280
};
void VisitPlayer_140434D50(); // 0x140434D50
void VisitPlayer_1404355E0(); // 0x1404355E0

void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0

// Quest event: when unit 246 is the target and the quest is pending, set the state, visit the players twice and
// clear the pending handler.
// 0x140435B90
void sub_0000000140435B90(Quest_140435B90* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 246)
        return;
    if (quest->pending == 1) {
        quest->lastState = quest->bAltState ? 4 : 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer_140434D50);
        quest->flags = 0;
        quest->pending = 0;
        quest->handler = nullptr;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, VisitPlayer_1404355E0);
    }
}
