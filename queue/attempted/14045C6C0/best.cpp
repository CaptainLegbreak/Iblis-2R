#include "D2Assert.h"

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
struct StatList
{
    char unk0x00[0x20];
    int nState;                             // 0x20
    char unk0x24[0x44];
    StatList* pNext;                        // 0x68
};
struct StatListEx
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xB0];
    StatList* pFirstList;                   // 0x0D0
    StatList* pSecondList;                  // 0x0D8
    char unk0x0E0[0xA50];
    unsigned int aStateFlags[1];            // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x24];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x58];
    StatListEx* pStatListEx;                // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillsTxt
{
    char unk0x000[0x194];
    int nCalc0x194;                         // 0x194
};
struct D2DataTablesStrc
{
    char unk0x0000[0x2D0];
    int nStateCount;                        // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250EA0

inline int STATLIST_GetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(pStatList, nStat << 16 | nLayer, pRecord);
}

D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void sub_000000014045C470(D2UnitStrc* pSeedUnit, D2UnitStrc* pUnit, int nWeapon, int nLevel, int bShield, int bWeapon);   // 0x000000014045C470

inline bool STATES_HasFlag(const unsigned int* pFlags, int nState)
{
    return pFlags[nState >> 5] & (1 << (nState & 31));
}

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStateCount)
        return false;
    StatListEx* pStatListEx = pUnit->pStatListEx;
    return pStatListEx && pStatListEx->dwFlags < 0 && STATES_HasFlag(pStatListEx->aStateFlags, nState);
}

inline StatList* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    StatListEx* pStatListEx = pUnit->pStatListEx;
    if (pStatListEx && pStatListEx->dwFlags < 0 && nState)
    {
        for (StatList* pList = pStatListEx->pFirstList; pList; pList = pList->pNext)
        {
            if (pList->nState == nState)
                return pList;
        }
        for (StatList* pList = pStatListEx->pSecondList; pList; pList = pList->pNext)
        {
            if (pList->nState == nState)
                return pList;
        }
    }
    return nullptr;
}

inline unsigned int ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned char UNITS_GetItemsTxtVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline int SKILLS_GetArmorLevel(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (!STATES_CheckState(pUnit, 0x61))
        return 1;
    StatList* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 0x61);
    if (!pStatList)
        return 1;
    // the original looks the record of stat 0x15E up here and doesn't use it
    sub_00000001400F94C0(pUnit->nItemsTxtVersion, 0x15E);
    return STATLIST_GetStatValue(pUnit->nItemsTxtVersion, pStatList, 0x15F, 0);
}

// Dresses a summoned monster for the skill: the armour by the level of the owner's armour state, the shield by chance.
// 0x000000014045C6C0
void sub_000000014045C6C0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nWeapon, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(UNITS_GetItemsTxtVersion(pOwner), nSkillId);
    const int nArmorLevel = SKILLS_GetArmorLevel(pOwner);
    int bShield = 0;
    if (nSkillLevel > 2)
    {
        const int nChance = sub_00000001402C1610(pGame->nItemsTxtVersion, pOwner, pSkillsTxt->nCalc0x194, nSkillId, nSkillLevel);
        if ((int)(ITEMS_RollRandomNumber(UNITS_GetSeed(pOwner)) % 100) < nChance)
            bShield = 1;
    }
    sub_000000014045C470(pOwner, pUnit, nWeapon, nArmorLevel, bShield, 0);
}
