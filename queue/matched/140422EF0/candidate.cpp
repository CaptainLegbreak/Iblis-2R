struct D2GameStrc;
struct Quest {
    void* callbacks;
    D2GameStrc* game;
    unsigned char reserved;
    bool active;
    unsigned char unknown;
    unsigned char lastState;
    unsigned char stage;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char data[4];
    bool ready;
    unsigned char extra[150];
    int phase;
    int remaining;
};
void VisitPlayer(); // 0x140422450
struct D2UnitStrc;
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0

// 0x140422EF0
void sub_0000000140422EF0(Quest* quest)
{
    if (!quest->active || quest->stage == 5 || --quest->remaining || !quest->ready || quest->phase != 2)
        return;
    quest->flags = 0;
    quest->lastState = 3;
    SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
}
