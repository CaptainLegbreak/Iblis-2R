// iblis: std:c++17
 
#include "D2Assert.h"


struct D2UnitStrc;
struct D2StatStrc
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct D2StatsArrayStrc
{
    D2StatStrc* pStat;                      // 0x00
    unsigned long long nStatCount;          // 0x08
};
struct StatList
{
    char unk0x000[0x1C];
    int flags;                              // 0x1C
    char unk0x020[0x30 - 0x20];
    D2StatsArrayStrc stats;                 // 0x30
    char unk0x040[0xA0 - 0x40];
    D2UnitStrc* pOwner;                     // 0xA0
    char unk0x0A8[0xAF0 - 0xA8];
    unsigned int aStateFlags[32];           // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char unk0x010[0x88 - 0x10];
    StatList* stats;                        // 0x088
    char unk0x090[0x128 - 0x90];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct StatRecord
{
    char unk0x00[5];
    unsigned char nFlags;                   // 0x05
    char unk0x06[0x0E];
    unsigned char nShift;                   // 0x14
    char unk0x15[0x13];
    int nMinimum;                           // 0x28
};
struct D2UnitModeStrc
{
    int bDead;                              // 0x00
    int aUnk0x04[4];                        // 0x04
};
extern D2UnitModeStrc g_000000014156F0B0[16];   // 0x000000014156F0B0
extern D2UnitModeStrc g_000000014156F1F0[16];   // 0x000000014156F1F0
extern D2UnitModeStrc g_000000014156F330[20];   // 0x000000014156F330
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140180910
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
StatRecord* STATLIST_FindStat(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int STATLIST_SetStatValue(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x000000014020E3E0
void sub_0000000140262540(D2UnitStrc* unit);   // 0x0000000140262540
void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
int sub_0000000140255BE0(D2UnitStrc* pUnit, unsigned int nEntry);   // 0x0000000140255BE0
// iblis: differs only the low 32 bits of the result are tested here

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

// 0x0000000141578E10
const unsigned int g_dwInverseBitMasks[32] =
{
    0xFFFFFFFE, 0xFFFFFFFD, 0xFFFFFFFB, 0xFFFFFFF7, 0xFFFFFFEF, 0xFFFFFFDF, 0xFFFFFFBF, 0xFFFFFF7F,
    0xFFFFFEFF, 0xFFFFFDFF, 0xFFFFFBFF, 0xFFFFF7FF, 0xFFFFEFFF, 0xFFFFDFFF, 0xFFFFBFFF, 0xFFFF7FFF,
    0xFFFEFFFF, 0xFFFDFFFF, 0xFFFBFFFF, 0xFFF7FFFF, 0xFFEFFFFF, 0xFFDFFFFF, 0xFFBFFFFF, 0xFF7FFFFF,
    0xFEFFFFFF, 0xFDFFFFFF, 0xFBFFFFFF, 0xF7FFFFFF, 0xEFFFFFFF, 0xDFFFFFFF, 0xBFFFFFFF, 0x7FFFFFFF
};

__forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}
__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int UNITS_IsDeadMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    const int nMode = pUnit->mode;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return g_000000014156F330[nMode].bDead;
    case 1:
        return (pUnit->dwClassId >= 410 ? g_000000014156F0B0 : g_000000014156F1F0)[nMode].bDead;
    }
    return 0;
}
__forceinline int STATLIST_CopyStats(StatList* pStatList, D2StatStrc* pStats, int nMax)
{
    unsigned long long nCount = nMax;
    if (pStatList->stats.nStatCount < nCount)
        nCount = pStatList->stats.nStatCount;
    const D2StatStrc* pStat = pStatList->stats.pStat;
    const D2StatStrc* pEnd = pStat + nCount;
    for (; pStat != pEnd; ++pStat, ++pStats)
    {
        pStats->nKey = pStat->nKey;
        pStats->nValue = pStat->nValue;
    }
    return (int)nCount;
}
__forceinline bool STATLIST_IsUnits(StatList* pStatList)
{
    if (pStatList->flags >= 0)
        return false;
    D2UnitStrc* pOwnerLocal = pStatList->pOwner;
    D2UnitStrc*& pOwner = pOwnerLocal;
    return UNITS_GetType(pOwner) == 0 || UNITS_GetType(pOwner) == 1;
}
__forceinline int STATLIST_ClampValue(StatList* pStatList, StatRecord* pRecord, const D2StatStrc* pStat)
{
    if (!pRecord)
        return 0;
    int nValue = pStat->nValue;
    if ((pRecord->nFlags & 2) && STATLIST_IsUnits(pStatList) && nValue < pRecord->nMinimum)
        nValue = pRecord->nMinimum << pRecord->nShift;
    return nValue;
}
// The verified body of 0x00000001402554A0, inlined here.
__forceinline void STATLIST_ToggleStateInline(D2UnitStrc* pUnit, int nState, int nOn)
{
    if (nState < 0)
        return;
    if (nState >= GetTables(GetVersion(pUnit))->nStates)
        return;
    StatList* pStats = pUnit->stats;
    if (pStats && pStats->flags < 0 && nState < 511)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned long long nBit = static_cast<unsigned long long>(nState) & 31;
        const unsigned int nOld = pStats->aStateFlags[nIndex];
        const unsigned int nMask = g_dwBitMasks[nBit];
        const unsigned int nWas = nOld & nMask;
        if (nOn)
            pStats->aStateFlags[nIndex] = nMask | nOld;
        else
            pStats->aStateFlags[nIndex] = nOld & g_dwInverseBitMasks[nBit];
        if (!nWas && nOn || nWas && !nOn)
        {
            const unsigned char nVersion = pUnit->nItemsTxtVersion;
            const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
            pStats->aStateFlags[nOffset + nIndex] |= nMask;
            Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
            if (nOn)
            {
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
            else
            {
                if (pRecord && (pRecord->nStateFlags & 2) && !sub_0000000140255BE0(pUnit, 17))
                    pUnit->secondaryFlags &= ~8u;
            }
        }
    }
    sub_0000000140262540(pUnit);
}

__forceinline unsigned short STATKEY_GetStat(int nKey) { return (unsigned short)(nKey >> 16); }
__forceinline int STATLIST_GetValue(unsigned char nVersion, StatList* pStatList, const D2StatStrc* pStat)
{
    return STATLIST_ClampValue(pStatList, STATLIST_FindStat(nVersion, STATKEY_GetStat(pStat->nKey)), pStat);
}

// Drops the stats of a list that have run out by the given frame and keeps the unit's state 185 on while any is left; returns
// the least value left, or -1 without one.
// 0x000000014024A1E0
int sub_000000014024A1E0(D2UnitStrc* pUnit, StatList* pStatList, int nFrame)
{
    if (pStatList && !UNITS_IsDeadMode(pUnit))
    {
        D2StatStrc aStats[512];
        int nNext = 0x7FFFFFFF;
        const int nStats = STATLIST_CopyStats(pStatList, aStats, 511);
        const unsigned char nVersion = GetVersion(pUnit);
        for (int i = 0; i < nStats; ++i)
        {
            const D2StatStrc& tStat = aStats[i];
            const int& nKey = tStat.nKey;
            const int nStat = STATKEY_GetStat(nKey);
            const int nValue = STATLIST_GetValue(nVersion, pStatList, &aStats[i]);
            if (nValue <= nFrame)
                STATLIST_SetStatValue(nVersion, pStatList, nStat, 0, (unsigned short)nKey);
            else if (nValue < nNext)
                nNext = nValue;
        }
        if (nNext != 0x7FFFFFFF)
        {
            STATLIST_ToggleStateInline(pUnit, 185, 1);
            return nNext;
        }
    }
    STATLIST_ToggleState(pUnit, 185, 0);
    return -1;
}
