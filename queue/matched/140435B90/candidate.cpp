struct Game;
struct Unit_140435B90 {
    int type;
    int classId;
};
struct Event_140435B90 {
    void* reserved[2];
    Unit_140435B90* target;
};
#pragma pack(push, 1)
struct Quest_140435B90 {
    void* callbacks;
    Game* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[5];
    unsigned char pending;                  // 0x22
    unsigned char data23[25];
    unsigned char finished;                 // 0x3C
    unsigned char remaining[0x243];
    void* handler;                          // 0x280
};
#pragma pack(pop)
struct D2GameStrc;
struct D2UnitStrc;
int sub_0000000140434D50(D2GameStrc*, D2UnitStrc*); // 0x140434D50
void sub_00000001404355E0(); // 0x1404355E0
// iblis: differs this unit's own view of the types; same registers and sizes
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x140378CE0
// iblis: differs this unit's own view of the types; same registers and sizes

inline void SetState(Quest_140435B90* quest, unsigned char state) { quest->lastState = state; }

// 0x140435B90
void sub_0000000140435B90(Quest_140435B90* quest, Event_140435B90* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 246)
        return;
    if (quest->pending == 1) {
        Game* game = quest->game;
        const_cast<volatile Quest_140435B90*>(quest)->lastState = quest->finished == 0 ? 1 : 4;
        SUNIT_IterateUnitsOfType(game, 0, nullptr, reinterpret_cast<void (*)()>(sub_0000000140434D50));
        quest->flags = 0;
        volatile Quest_140435B90* current = quest;
        current->pending = 0;
        quest->handler = nullptr;
        SUNIT_IterateUnitsOfType(current->game, 0, nullptr, sub_00000001404355E0);
    }
}
