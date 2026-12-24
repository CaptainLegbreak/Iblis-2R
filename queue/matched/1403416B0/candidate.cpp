struct D2GameStrc;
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
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char padding[8];
    unsigned char flags;
    unsigned char data[136];
    unsigned char pending;
};
void VisitPlayer(); // 0x140340B10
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

// 0x1403416B0
bool sub_00000001403416B0(D2GameStrc* game, Quest* quest)
{
    if (quest->lastState != 4) {
        quest->flags = 0;
        quest->lastState = 4;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
    quest->pending = 0;
    return true;
}
