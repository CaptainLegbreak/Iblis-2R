struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Unit
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit* unit, int stat, unsigned short layer);   // 0x0000000140254600

struct Event_1403C7F40
{
    void* pContext;                         // 0x00
    int nKind;                              // 0x08
    int nMin;                               // 0x0C
    int nMax;                               // 0x10
    bool bFlag;                             // 0x14
};
int sub_00000001403C8020(D2GameStrc* pGame, Unit* pUnit, Unit* pTarget, Event_1403C7F40* pEvent);   // 0x00000001403C8020

inline unsigned long long ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return lSeed;
}

// With the chance the unit's stat gives (packed stat id and layer), fires event 4 (10 to 10) at the target; the flag is
// set for type 6. 0 when it does not fire.
// 0x00000001403C7F40
int sub_00000001403C7F40(D2GameStrc* pGame, int nType, Unit* pUnit, Unit* pTarget, void* pContext, unsigned int nStat)
{
    if (!pUnit || !pTarget)
        return 0;
    const int nChance = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, nStat >> 16, (unsigned short)nStat);
    if (nChance <= 0)
        return 0;
    if ((int)((unsigned int)ITEMS_RollRandomNumber(&pUnit->pSeed) % 100) >= nChance)
        return 0;
    Event_1403C7F40 tEvent;
    tEvent.pContext = pContext;
    tEvent.nKind = 4;
    tEvent.nMin = 10;
    tEvent.nMax = 10;
    tEvent.bFlag = nType == 6;
    // non-original: the game argument is left out (LTCG dropped both leading arguments of 0x1403C8020, so the game is
    // not kept alive across the stat call)
    return sub_00000001403C8020(nullptr, pUnit, pTarget, &tEvent);
}
