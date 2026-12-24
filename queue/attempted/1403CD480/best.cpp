struct D2GameStrc;
struct Quest {
    void* callbacks;
    D2GameStrc* game;
    unsigned char state;
    bool active;
};
extern int questDebug; // 0x141D70684
void LogQuest(D2GameStrc*, const char*, int, int); // 0x14031BB80
void VisitPlayer(); // 0x1403CB890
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

// 0x1403CD480
void ACT1Q4_Callback04_ItemPickedUp(Quest* quest, void* event)
{
    if (questDebug)
        LogQuest(quest->game, "cairn stone item acquired", 25, 4);
    if (quest->active)
        SUNIT_IterateUnitsOfType(quest->game, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*,D2UnitStrc*,void*)>(VisitPlayer));
}
