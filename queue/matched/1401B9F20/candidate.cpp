#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UsedSkillStrc
{
    char p00[0x24];
    int nParam;                             // 0x24
};
struct D2SkillListStrc
{
    char p00[0x18];
    D2UsedSkillStrc* pUsedSkill;            // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char p04[0x84];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x70];
    D2SkillListStrc* pHolder;               // 0x100
    char p108[0x20];
    unsigned int secondaryFlags;                  // 0x128
    char p12C[0x91];
    unsigned char tableIndex;                 // 0x1BD
};
struct Settings_077F30
{
    char p00[0x08];
    int nTime;                              // 0x08
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
struct Record_1401B7560
{
    char p00[0x190];
    int aCalc[4];                           // 0x190
};
struct Record_140180910
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
struct Tables_1401B9F20
{
    char p00[0x298];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1401B9F20* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240

__forceinline Tables_1401B9F20* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xAF0);
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}

__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < GetTables(GetVersion(pUnit))->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_0000000140262540(pUnit);
    }
}

inline D2UsedSkillStrc* GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return nullptr;
    return pUnit->pHolder->pUsedSkill;
}

// Starts a skill that lasts: keeps the time it ends at in the used skill and puts the unit in state 12.
// 0x00000001401B9F20
int sub_00000001401B9F20(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nVersion = GetVersion(pUnit);
    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    D2UsedSkillStrc* pUsed = GetUsedSkill(pUnit);
    if (!pUsed)
        return 0;
    int nLength = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->aCalc[1], nSkillId, nSkillLevel);
    if (nLength < 1)
        nLength = 1;
    pUsed->nParam = nLength * 40 + g_0000000141D22448->nTime;
    if (!CheckState(pUnit, 12))
        EnableState(pUnit, 12);
    return 1;
}
