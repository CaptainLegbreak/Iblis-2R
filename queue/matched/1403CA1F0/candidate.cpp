struct D2GameStrc;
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
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[5];
    unsigned char pending;
    unsigned char deferred;
};
#pragma pack(pop)
void VisitPlayer(); // 0x1403CA140
void UpdatePlayer(); // 0x1403CA0C0
struct D2UnitStrc;
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0

struct Owner_14031C510;
void IteratePlayers(Owner_14031C510* pOwner, int nState, void* pArg, UnitCallback_14032D5F0 pfnCallback, char nIterate);   // 0x000000014031C510

// 0x1403CA1F0
void sub_00000001403CA1F0(Quest* quest, Event* event)
{
    int classId = !event->target ? -1 : event->target->classId;
    if (static_cast<unsigned short>(classId) != 154)
        return;
    if (quest->pending == 1) {
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
        quest->flags = 0;
        quest->lastState = 1;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer));
        quest->pending = 0;
    } else if (quest->deferred == 1) {
        quest->flags = 0;
        IteratePlayers((Owner_14031C510*)quest, 13, 0, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(UpdatePlayer), true);
        quest->deferred = 0;
    }
}
