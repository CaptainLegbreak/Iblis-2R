// Decides whether a monster becomes a champion of its level's event: the monster must be a live, plain, valid monster
// whose records allow it, its level index must have an active entry, and a roll against the entry's chance must pass
// (after 0x1403DF660's own check); the chance is written back and the game's counter moves on, kept in [1, limit].
#include "D2Assert.h"

struct D2StatListStrc;
struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x58];
    int nOwnerIndex;                        // 0x074
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    short wClassId;                         // 0x004
    char p006[0xA];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char p030[0xF4];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x95];
    unsigned char tableIndex;               // 0x1BD
};
struct D2EventEntry_1403DD7C0
{
    char p000[0x2F0];
    unsigned char bFlag;                    // 0x2F0
};
struct D2ActiveEntry_1403DD7C0
{
    int nIndex;                             // 0x00
    char p04[0xC];
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;              // 0x104
    char p105;
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0xC9];
    D2EventEntry_1403DD7C0* pEntries[1];    // 0x1D0
    char p1D8[0x5820 - 0x1D8];
    D2ActiveEntry_1403DD7C0* pActive;       // 0x5820
    unsigned long long nActive;             // 0x5828
    char p5830[0x18F58 - 0x5830];
    int nCounter;                           // 0x18F58
};
struct D2DataTablesStrc
{
    char p000[0x1488];
    int nLevelsRecords;              // 0x1488
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2MonStatsTxt_14006CAE0
{
    char p00[0x3F];
    signed char nFlags3F;                   // 0x3F
};
struct Linked_14006CB50
{
    char p00[0x5];
    unsigned char nFlags;                 // 0x05
    char p06[0x5];
    unsigned char nFlag0B;                  // 0x0B
    char p0C[0xE4];
    unsigned char nFlagsF0;                 // 0xF0
};
struct Defaults_1402C4160
{
    int n00;                                // 0x00
    int nLimit;                             // 0x04
};
struct D2Chance_1403DD7C0
{
    char p00[0x38];
    float fChance;                          // 0x38
};

bool sub_0000000140297EA0(D2UnitStrc* pUnit);   // 0x0000000140297EA0
// iblis: differs takes this file's D2UnitStrc, the same unit pointer
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
D2MonStatsTxt_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs returns this file's view of the record, only its +0x3F flag byte
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
float sub_0000000140334C70(D2GameStrc* pGame, int nIndex, bool bActive, float* pChance, D2Chance_1403DD7C0** ppChance);   // 0x0000000140334C70
bool sub_00000001403DF660(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403DF660
Defaults_1402C4160* sub_00000001402C4160(unsigned char nVersion, int nIndex);   // 0x00000001402C4160

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}
inline D2MonsterDataStrc* MonsterData(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}
template <class T> inline const T& Max_1403DDAC0(const T& a, const T& b) { return a < b ? b : a; }
template <class T> inline const T& Clamp_1403DDAC0(const T& v, const T& lo, const T& hi) { return v < lo ? lo : v > hi ? hi : v; }

inline bool IsActive(D2GameStrc* pGame, int nIndex)
{
    D2ActiveEntry_1403DD7C0* pEnd = pGame->pActive + pGame->nActive;
    for (D2ActiveEntry_1403DD7C0* p = pGame->pActive; p != pEnd; ++p)
    {
        if (p->nIndex == nIndex)
            return true;
    }
    return false;
}
__forceinline int Flag3F(const D2MonStatsTxt_14006CAE0* r)
{
    return (r->nFlags3F & 0x80) != 0;
}
__forceinline int Flag05(const Linked_14006CB50* r)
{
    if (r)
        return r->nFlags & 0x20;
    return 0;
}
__forceinline int FlagF0(const Linked_14006CB50* r)
{
    if (r)
        return r->nFlagsF0 & 4;
    return 0;
}

// 0x00000001403DD7C0
bool sub_00000001403DD7C0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return false;
    const unsigned char nVersion = pUnit->tableIndex;
    if (!sub_0000000140297EA0(pUnit) || STATLIST_GetUnitAlignment(pUnit))
        return false;

    const int nClassId = pUnit->wClassId;
    D2MonStatsTxt_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, nClassId);
    if (!pMonStats || Flag3F(pMonStats))
        return false;
    Linked_14006CB50* pLinked = sub_000000014006CB50(nVersion, nClassId);
    if (Flag05(pLinked))
        return false;
    D2MonsterDataStrc* pData = MonsterData(pUnit);
    if (pData && (pData->nTypeFlags & 0x600))
        return false;
    if (pUnit->dwFlagEx & 0x20000)
        return false;
    if (pUnit->dwFlagEx & 0x4000000)
        return false;
    pLinked = sub_000000014006CB50(pUnit->tableIndex, nClassId);
    if (!FlagF0(pLinked))
        return false;
    pLinked = sub_000000014006CB50(pUnit->tableIndex, nClassId);
    if (!pLinked || !pLinked->nFlag0B)
        return false;

    pData = MonsterData(pUnit);
    if (!pData)
        return false;
    const int nIndex = pData->nOwnerIndex;
    if (nIndex <= 0 || nIndex >= GetTables(pGame->nItemsTxtVersion)->nLevelsRecords)
        return false;

    D2EventEntry_1403DD7C0* pEntry = pGame->pEntries[nIndex];
    bool bActive;
    if (!pEntry)
    {
        bActive = false;
    }
    else
    {
        bool bFound = IsActive(pGame, nIndex);
        bActive = bFound != pEntry->bFlag ? false : bFound;
    }

    {
    float fChance = 0.0f;
    D2Chance_1403DD7C0* pChance = nullptr;
    const float fWeight = sub_0000000140334C70(pGame, nIndex, bActive, &fChance, &pChance);
    if (0.0f >= fWeight)
        return false;
    const float fRoll = (float)SEED_RollRandomNumber(&pUnit->tSeed) * 2.3283064e-10f * 100.0f;
    if (!(fRoll <= fWeight))
        return false;
    if (!sub_00000001403DF660(pGame, pUnit))
        return false;
    if (pChance)
        pChance->fChance = fChance;
    }

    Defaults_1402C4160* pRecord = sub_00000001402C4160(pGame->nItemsTxtVersion, pGame->nSlot);
    const int nLimit = pRecord ? pRecord->nLimit : 0;
    const int nOne = 1;
    const int& nMax = Max_1403DDAC0(nOne, nLimit);
    pGame->nCounter = Clamp_1403DDAC0(pGame->nCounter + nOne, nOne, nMax);
    return true;
}
