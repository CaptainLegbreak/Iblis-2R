#include "D2Assert.h"
typedef unsigned char uint8_t;
struct Record_1401B7560
{
    char a000[0x184];
    short nMostLevel;                       // 0x184
    char a186[0x214 - 0x186];
    short nValue_214;                       // 0x214
    char a216[0x2EC - 0x216];
};
struct D2DataTablesStrc
{
    char unk0x00[0x11B0];
    Record_1401B7560* pRecords_11E8;        // 0x11B0
    unsigned long long nRecords_11F0;       // 0x11B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

inline int GetLevel_140288D00(uint8_t nVersion, int nId)
{
    const Record_1401B7560* const p = sub_0000000140067390(nVersion, nId);
    if (!p)
        return 0x7FFFFFFF;
    return p->nValue_214;
}
// The highest level of a skill, 20 where the table gives none.
static __forceinline int GetMostLevel(uint8_t nVersion, int nId)
{
    D2_ASSERT((uint8_t)(nVersion - 1) <= 2);
    const D2DataTablesStrc* const pDataTables = g_aDataTables[nVersion].pDataTables;
    if (nId >= 0 && (unsigned long long)nId < pDataTables->nRecords_11F0)
    {
        const int nMost = pDataTables->pRecords_11E8[nId].nMostLevel;
        if (nMost > 0)
            return nMost;
        return 20;
    }
    return 20;
}
// The same once more, spelled the other way (non-original: the original asks twice through one helper).
static __forceinline int GetMostLevelAgain(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    const D2DataTablesStrc* const pDataTables = g_aDataTables[nVersion].pDataTables;
    if (nId >= 0 && (unsigned long long)nId < pDataTables->nRecords_11F0)
    {
        int nMost = pDataTables->pRecords_11E8[nId].nMostLevel;
        if (nMost <= 0)
            nMost = 20;
        return nMost;
    }
    return 20;
}
#define AT_LEAST(n, nLeast) ((n) < (nLeast) ? (nLeast) : (n))

// The level of the skill nId for a source of level nLevel: 0 stands for one level per four levels above the skill's own, a negative number for that many
// steps up to level 99; at least 1, and in the first case at most the skill's highest.
// 0x0000000140288D00
int sub_0000000140288D00(uint8_t nVersion, int nSkillLevel, int nLevel, int nId)
{
    int nResult = nSkillLevel;
    if (nResult == 0)
    {
        const int n = (nLevel - GetLevel_140288D00(nVersion, nId)) / 4 + 1;
        const int nMost = GetMostLevel(nVersion, nId);
        const int nAtLeast1 = n > 1 ? n : 1;
        nResult = nAtLeast1 < nMost ? nAtLeast1 : GetMostLevelAgain(nVersion, nId);
    }
    else if (nResult < 0)
    {
        const int nFirst = GetLevel_140288D00(nVersion, nId);
        const int nLeft = AT_LEAST(99 - nFirst, 1);
        const int nStep = AT_LEAST(-(nLeft / nResult), 1);
        nResult = (nLevel - nFirst) / nStep;
        if (nResult <= 0)
            nResult = 1;
    }
    return nResult;
}
