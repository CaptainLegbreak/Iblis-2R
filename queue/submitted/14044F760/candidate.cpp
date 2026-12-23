#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pPrevLink;              // 0x68
    char unk0x70[0x60];
    D2StatListStrc* first;            // 0xD0
    D2StatListStrc* second;               // 0xD8
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x48];
    void* pUnkD8;                            // 0x0D8
    char unk0xE0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

struct List;
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give
struct Unit_14045B500;
void sub_00000001404369E0(D2GameStrc* pGame, Unit_14045B500* pUnit);   // 0x00000001404369E0

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx || pStatListEx->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pStatList = pStatListEx->first; pStatList; pStatList = pStatList->pPrevLink)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    for (D2StatListStrc* pStatList = pStatListEx->second; pStatList; pStatList = pStatList->pPrevLink)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    return nullptr;
}

__forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2StatListStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx || pStatListEx->dwFlags >= 0)
        return nullptr;
    D2StatListStrc* pStatList = pStatListEx->first;
    for (; pStatList; pStatList = pStatList->pPrevLink)
    {
        if (pStatList->dwFlags & nFlag)
            return pStatList;
    }
    return nullptr;
}

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline void STATLIST_FreeList(unsigned char nVersion, D2UnitStrc* pUnit, D2StatListStrc*& pStatList)
{
    sub_0000000140252850(pUnit->nItemsTxtVersion, pStatList);
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(nVersion, reinterpret_cast<List*>(pStatList));
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Ends the conversion of a monster: gives it its own level and life back and drops the lists that came with it.
// 0x000000014044F760
void sub_000000014044F760(unsigned char nVersion, D2UnitStrc* pUnit, int nState)
{
    sub_0000000140379F40(pUnit, 0, 1);
    sub_000000014029D1C0(pUnit, nState, 0);
    D2_ASSERT(pUnit);
    sub_00000001404369E0(static_cast<D2GameStrc*>(pUnit->pUnkD8), reinterpret_cast<Unit_14045B500*>(pUnit));
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 109);
    if (pStatList)
    {
        const int nLevel = STATLIST_GetBaseStatValue(nVersion, pStatList, 176, 0);
        const int nMaxLife = STATLIST_GetBaseStatValue(nVersion, pStatList, 177, 0);
        const int nConvertedMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit) >> 8;
        const int nConvertedLife = STATLIST_UnitGetStatValue(pUnit, 6, 0) >> 8;
        int nLife = sub_0000000140116EB0(nMaxLife, nConvertedLife, nConvertedMaxLife);
        nLife = MIN(MAX(nLife, 1), nConvertedMaxLife);
        STATLIST_SetUnitStat(pUnit, 12, nLevel, 0);
        STATLIST_SetUnitStat(pUnit, 6, nLife << 8, 0);
        STATLIST_SetUnitStat(pUnit, 7, nMaxLife << 8, 0);
        STATLIST_FreeList(nVersion, pUnit, pStatList);
    }
    pStatList = STATLIST_GetStatListFromUnitAndFlag(pUnit, 8);
    while (pStatList)
    {
        STATLIST_FreeList(nVersion, pUnit, pStatList);
        pStatList = STATLIST_GetStatListFromUnitAndFlag(pUnit, 8);
    }
}
