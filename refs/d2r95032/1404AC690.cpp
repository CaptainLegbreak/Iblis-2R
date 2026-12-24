struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[8];
    int mode;                               // 0x0C
    char pad10[0xE8 - 0x10];
    int nOwnerType;                         // 0xE8
    int nOwnerId;                           // 0xEC
    char padF0[0x124 - 0xF0];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                   // 0x128
};
struct MonStats_1404AC690
{
    char pad000[0x90];
    short aDelay[3];                        // 0x90
};
struct Args_1404AC690
{
    char pad00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char pad18[0x10];
    MonStats_1404AC690* pMonStats;          // 0x28
    char pad30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct Search_1404AC690
{
    char pad00[0x20];
    int nRange;                             // 0x20
    char pad24[0x4C];
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
D2UnitStrc* sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
// iblis: differs here its result, the unit the search found, is used
void sub_00000001404AC2E0();   // 0x00000001404AC2E0
void sub_00000001404AC4B0(D2UnitStrc* pFound, D2UnitStrc* pUnit);   // 0x00000001404AC4B0
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int); // 0x000000014042C5B0

inline bool IsAlive_1404AC690(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode != 0 && pUnit->mode != 17;
    case 1:
        return pUnit->mode != 0 && pUnit->mode != 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return false;
        return true;
    }
}

inline D2UnitStrc* GetOwnTarget_1404AC690(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

// Monster AI: while the unit's own target is still alive it only waits; otherwise, when it has a target to look for,
// searches around it (range 400) and acts on what it finds before waiting.
// 0x00000001404AC690
void sub_00000001404AC690(D2GameStrc* pGame, D2UnitStrc* pUnit, Args_1404AC690* pArgs)
{
    D2UnitStrc* pTarget = pArgs->pTarget;
    MonStats_1404AC690* pMonStats = pArgs->pMonStats;
    D2UnitStrc* pOwnTarget = GetOwnTarget_1404AC690(pGame, pUnit);
    unsigned char nDifficulty = pArgs->nDifficulty;
    if (!(pOwnTarget && !(pOwnTarget->dwFlagEx & 0x10000) && IsAlive_1404AC690(pOwnTarget)) && pTarget)
    {
        Search_1404AC690 tSearch;
        tSearch.nRange = 400;
        D2UnitStrc* pFound = sub_0000000140414A50(pGame, pUnit, &tSearch, sub_00000001404AC2E0, 1);
        if (pFound)
        {
            sub_00000001404AC4B0(pFound, pUnit);
            sub_000000014042C5B0(pGame, pUnit, pMonStats->aDelay[nDifficulty]);
        }
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStats->aDelay[nDifficulty]);
}
