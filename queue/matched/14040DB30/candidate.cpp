struct Record_1401B7560
{
    char unk0x000[0x1A8];
    int nCalc0x1A8;                         // 0x1A8
    int nCalc0x1AC;                         // 0x1AC
    int nCalc0x1B0;                         // 0x1B0
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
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
struct Event_14037C2A0
{
    void* pContext;                         // 0x00
    int nKind;                              // 0x08
    int nMin;                               // 0x0C
    int nMax;                               // 0x10
    bool bFlag;                             // 0x14
};
struct SkillAndLevel
{
    int nSkillId;                           // 0x00
    int nSkillLevel;                        // 0x04
};
typedef int (*EventCallback)(D2GameStrc* pGame, int nType, Unit* pUnit, Unit* pTarget, void* pContext, unsigned int nStat, int nArg7, int nArg8, void* pArg9);

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int STATLIST_UnitGetItemStatOrSkillStatValue(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E7C0
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
int sub_000000014037C2A0(D2GameStrc* pGame, int nType, Unit* pUnit, Unit* pTarget, void* pContext, unsigned int nStat);   // 0x000000014037C2A0
int sub_000000014037C380(D2GameStrc* pGame, Unit* pUnit, Unit* pTarget, Event_14037C2A0* pEvent);   // 0x000000014037C380

inline unsigned long long ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return lSeed;
}

// 0x14037C2A0 with the kind and the amounts taken from the skill
inline int SKILLS_RollEvent(D2GameStrc* pGame, int nType, Unit* pUnit, Unit* pTarget, void* pContext, unsigned int nStat, int nSkillId, int nSkillLevel)
{
    if (!pUnit || !pTarget)
        return 0;
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const int nChance = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, nStat >> 16, (unsigned short)nStat);
    if (nChance <= 0)
        return 0;
    if ((int)((unsigned int)ITEMS_RollRandomNumber(&pUnit->pSeed) % 100) < nChance)
    {
        Event_14037C2A0 tEvent;
        tEvent.pContext = pContext;
        tEvent.bFlag = nType == 6;
        if (nType == 6)
            tEvent.nKind = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x1AC, nSkillId, nSkillLevel);
        else
            tEvent.nKind = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x1A8, nSkillId, nSkillLevel);
        tEvent.nMin = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x1B0, nSkillId, nSkillLevel);
        tEvent.nMax = tEvent.nMin;
        // the callee reads neither of its first two arguments and the image sets neither: 0x14037C2A0 passes null and
        // its unit; what was passed here isn't known
        return sub_000000014037C380(nullptr, nullptr, pTarget, &tEvent);
    }
    return 0;
}

// Runs an event callback for a skill. The event of 0x14037C2A0 takes its kind and amounts from the skill instead.
// 0x000000014040DB30
int sub_000000014040DB30(const SkillAndLevel* pSkill, D2GameStrc* pGame, int nType, Unit* pUnit, Unit* pTarget, void* pContext, unsigned int nStat, int nArg7, int nArg8, void* pArg9, EventCallback pfCallback)
{
    if (pfCallback == reinterpret_cast<EventCallback>(sub_000000014037C2A0))
    {
        return SKILLS_RollEvent(pGame, nType, pUnit, pTarget, pContext, nStat, pSkill->nSkillId, pSkill->nSkillLevel);
    }
    return pfCallback(pGame, nType, pUnit, pTarget, pContext, nStat, nArg7, nArg8, pArg9);
}
