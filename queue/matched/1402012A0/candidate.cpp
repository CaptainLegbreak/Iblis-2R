#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    int nStateId;                           // 0x20
    float fDelay;                           // 0x24
    char p28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* first;                  // 0xD0
    D2StatListStrc* second;                 // 0xD8
};
struct D2SkillRecordStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillRecordStrc* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char p10[0x14];
    int nParam1;                            // 0x24
    char p28[0x10];
    int nLevel;                             // 0x38
    char p3C[0x8];
    int nOwnerGuid;                         // 0x44
    char p48[0x4];
    int nCharges;                           // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x40];
    unsigned int n4C;                       // 0x4C
    unsigned int n50;                       // 0x50
    char p54[0x10];
    unsigned int nFrameCountPrecise;        // 0x64
    char p68[0x20];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x70];
    D2SkillListStrc* pHolder;               // 0x100
    char p108[0x20];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1401B7560
{
    char p00[0x36];
    unsigned char nAnimFrame;               // 0x36
    char p37[0x12B];
    short nOverlay;                         // 0x162
    short nSound;                           // 0x164
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
void sub_00000001400E2380(void* pUnit, int nOverlay, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6);   // 0x00000001400E2380
void sub_000000014010F530(int nSound, void* pUnit, void* pArg3, void* pArg4, bool bArg5);   // 0x000000014010F530
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the list hands its callback four values, and the callers here give it functions that take them
void ToggleStateOff(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x00000001401BD060
// iblis: differs the four values the list hands it; its body only passes two of them on

struct Tables_1402012A0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
    char p2D4[0xF94];
    int nOverlays;                          // 0x1268
};
struct D2DataTablesSlotStrc
{
    Tables_1402012A0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline Tables_1402012A0* GetTables(unsigned char nVersion)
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
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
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

inline D2StatListStrc* GetStateList(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStats = pUnit->stats;
    if (pStats && pStats->nFlags < 0 && nState)
    {
        for (D2StatListStrc* pList = pStats->first; pList; pList = pList->pNext)
            if (pList->nStateId == nState)
                return pList;
        for (D2StatListStrc* pList = pStats->second; pList; pList = pList->pNext)
            if (pList->nStateId == nState)
                return pList;
    }
    return nullptr;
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
                Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_00000001402AA2B0(pUnit);
    }
}

inline void SetExpiry(D2StatListStrc* pList, int nFrame)
{
    if (nFrame > 0)
        pList->nFlags |= 2;
    pList->fDelay = float(nFrame);
}

inline void SetFrame(D2UnitStrc* pUnit, int nFrame)
{
    const unsigned int nValue = (pUnit->n4C & 255) + (nFrame << 8);
    pUnit->n4C = nValue;
    pUnit->n50 = nValue;
}

// The unit's own copy of a skill, or else the highest one an item gives.
inline D2SkillStrc* GetSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pHolder)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pHolder->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nCharges == 0)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGuid == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGuid != -1 && pSkill->nLevel > pBest->nLevel)
                pBest = pSkill;
        }
    }
    return pBest;
}

// A skill start function: plays the skill's overlay and sound when the unit does not have state 12 yet, then either adds
// the state through a new stat list or, when the unit has it, restarts the animation and lets the list expire.
// 0x00000001402012A0
int sub_00000001402012A0(D2UnitStrc* pUnit, int nSkillId)
{
    const unsigned char nVersion = GetVersion(pUnit);
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    if (!CheckState(pUnit, 12))
    {
        if (pRecord->nOverlay > 0 && pRecord->nOverlay < GetTables(nVersion)->nOverlays)
            sub_00000001400E2380(pUnit, pRecord->nOverlay, 2, 0, 0, 0, 0);
        if (pRecord->nSound > 0)
            sub_000000014010F530(pRecord->nSound, nullptr, nullptr, nullptr, false);
    }
    D2StatListStrc* pList = GetStateList(pUnit, 12);
    if (!pList)
    {
        pList = AllocState(2, 20, pUnit->dwUnitType, pUnit->id);
        if (!pList)
            return 0;
        D2SkillStrc* pSkill = GetSkill(pUnit, nSkillId);
        if (!pSkill)
            return 0;
        pSkill->nParam1 = 0;
        Merge(pUnit, pList, 1);
        sub_0000000140255AD0(pList, ToggleStateOff);
        pList->nStateId = 12;
        EnableState(pUnit, 12);
        return 1;
    }
    SetFrame(pUnit, pRecord->nAnimFrame - 1);
    pUnit->nFrameCountPrecise = 0x800;
    SetExpiry(pList, 7);
    return 1;
}
