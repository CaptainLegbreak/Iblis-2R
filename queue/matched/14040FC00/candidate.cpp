struct D2GameStrc;
struct Quest {
    void* callbacks;
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[19];
    bool timerActive;
    bool started;
};
void VisitPlayer(); // 0x14040F770
void StartPlayer(); // 0x14040FB50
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

// 0x14040FC00
bool sub_000000014040FC00(D2GameStrc* game, Quest* quest)
{
    if (!quest->started) {
        quest->started = true;
        SUNIT_IterateUnitsOfType(game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(StartPlayer));
        return false;
    }
    {
        quest->flags = 0;
        quest->lastState = 4;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
    quest->timerActive = false;
    return true;
}
