struct D2GameStrc;
struct Unit_140416780;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xD4];
    void* pUnkD8;                           // 0xD8
};

typedef int (*UnitCallback_140416880)(D2GameStrc*, D2UnitStrc*);

unsigned short sub_000000014037E960(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014037E200(D2GameStrc* pGame, unsigned short nId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x000000014037E200
void sub_000000014037DF20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014037DF20
void sub_0000000140416780(void* pContext, Unit_140416780* pPlayer, Unit_140416780* pTarget);   // 0x0000000140416780

// Runs sub_0000000140416780 for the unit's id group, then sub_000000014037DF20.
// 0x0000000140416880
bool sub_0000000140416880(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int bSkip)
{
    if (bSkip)
        return false;

    unsigned short nId;
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        nId = sub_000000014037E960(pUnit->pUnkD8, pUnit);
    else
        nId = 0xFFFF;

    sub_000000014037E200(pGame, nId, (UnitCallback_140416880)sub_0000000140416780, pUnit);
    sub_000000014037DF20(pGame, pUnit);
    return true;
}
