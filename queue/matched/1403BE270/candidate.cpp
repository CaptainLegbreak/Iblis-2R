struct D2GameStrc;
struct Unit_1403BE170;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xD4];
    void* pUnkD8;                           // 0xD8
};

typedef int (*UnitCallback_1403BE270)(D2GameStrc*, D2UnitStrc*);

unsigned short PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x00000001403330E0
void IterateParty(D2GameStrc* pGame, unsigned short nId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x0000000140332B40
void sub_0000000140332860(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140332860
void sub_00000001403BE170(void* pContext, Unit_1403BE170* pPlayer, Unit_1403BE170* pTarget);   // 0x00000001403BE170

// Runs sub_00000001403BE170 for the unit's id group, then sub_0000000140332860.
// 0x00000001403BE270
bool sub_00000001403BE270(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int bSkip)
{
    if (bSkip)
        return false;

    unsigned short nId;
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        nId = PartyId(pUnit->pUnkD8, pUnit);
    else
        nId = 0xFFFF;

    IterateParty(pGame, nId, (UnitCallback_1403BE270)sub_00000001403BE170, pUnit);
    sub_0000000140332860(pGame, pUnit);
    return true;
}
