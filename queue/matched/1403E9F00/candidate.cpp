struct Game;
struct Unit_1403E9F00 {
    int type;
    int classId;
};
struct Event_1403E9F00 {
    void* reserved[2];
    Unit_1403E9F00* target;
};
#pragma pack(push, 1)
struct Quest_1403E9F00 {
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
int sub_00000001403E8F40(D2GameStrc*, D2UnitStrc*); // 0x1403E8F40
void sub_00000001403E9890(); // 0x1403E9890
// iblis: differs this unit's own view of the types; same registers and sizes
void SUNIT_IterateUnitsOfType(Game*, int, void*, void (*)()); // 0x14032D5F0
// iblis: differs this unit's own view of the types; same registers and sizes

inline void SetState(Quest_1403E9F00* quest, unsigned char state) { quest->lastState = state; }

// 0x1403E9F00
void sub_00000001403E9F00(Quest_1403E9F00* quest, Event_1403E9F00* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 246)
        return;
    if (quest->pending == 1) {
        Game* game = quest->game;
        const_cast<volatile Quest_1403E9F00*>(quest)->lastState = quest->finished == 0 ? 1 : 4;
        SUNIT_IterateUnitsOfType(game, 0, nullptr, reinterpret_cast<void (*)()>(sub_00000001403E8F40));
        quest->flags = 0;
        volatile Quest_1403E9F00* current = quest;
        current->pending = 0;
        quest->handler = nullptr;
        SUNIT_IterateUnitsOfType(current->game, 0, nullptr, sub_00000001403E9890);
    }
}
