struct D2GameStrc;
struct Quest {
    void* callbacks;
    D2GameStrc* game;
    unsigned char reserved[3];
    unsigned char lastState;
    unsigned char state;
    unsigned char padding[7];
    unsigned char flags;
    unsigned char reserved2[138];
    bool timerActive;
};
void VisitPlayer(); // 0x1403C7FF0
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

// 0x1403C88B0
bool sub_00000001403C88B0(D2GameStrc*, Quest* quest)
{
    if (quest->state == 4) {
        quest->flags = 0;
        quest->lastState = 5;
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
    }
    quest->timerActive = false;
    return true;
}
