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
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
    char unk0x1B[0xF];
    short nBaseClassId;                     // 0x2A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x4];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0xF4];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_1401B7560;
struct MonStatsRecord_1402BBF90
{
    char unk0x00[0x74];
    int nCalc0x74;                          // 0x74
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
char sub_0000000140296EC0(unsigned char nVersion, int* pUnit, void* pTarget, void* pSkillsTxt, int nFlags);   // 0x0000000140296EC0
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char nVersion, short nClassId);   // 0x00000001402BBF90
MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char nVersion, int nId);   // 0x00000001402BC010
int sub_00000001402C20E0(unsigned char version, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int calc);   // 0x00000001402C20E0

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
}

inline MonStatsRecord_1402BBF90* MONSTERS_GetRecord(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    if (pUnit->pMonsterData && pUnit->pMonsterData->nTypeFlag & 2)
        return sub_00000001402BC010(pUnit->nItemsTxtVersion, pUnit->pMonsterData->nBaseClassId);
    return sub_00000001402BBF90(pUnit->nItemsTxtVersion, pUnit->dwClassId);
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

// Whether a skill may take effect on a monster: it passes the skill's filter, and the unit rolls under the chance the
// monster's record gives.
// 0x0000000140452640
bool sub_0000000140452640(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId)
{
    if (UNITS_IsDead(pTarget))
        return false;
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!sub_0000000140296EC0(pGame->nItemsTxtVersion, reinterpret_cast<int*>(pUnit), reinterpret_cast<void*>(pTarget), reinterpret_cast<void*>(pSkillsTxt), 0))
        return false;
    MonStatsRecord_1402BBF90* pRecord = MONSTERS_GetRecord(pTarget);
    if (!pRecord)
        return false;
    const int nChance = sub_00000001402C20E0(pGame->nItemsTxtVersion, pTarget, pUnit, pRecord->nCalc0x74);
    if (nChance <= 0)
        return false;
    return (int)(ITEMS_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) <= nChance;
}
