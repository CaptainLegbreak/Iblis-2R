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
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x70];
    D2SkillListStrc* pHolder;               // 0x100
    char p108[0x20];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int frame;                              // 0x170
};
struct Record_1401B7560
{
    char p00[0x36];
    unsigned char nAnimFrame;               // 0x36
    char p37[0x1ED];
    short nMinMana;                         // 0x224
};
struct Record_1400F94C0;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250F10
// iblis: differs the same record under the type names this unit uses
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the list hands its callback four values, and the callers here give it functions that take them
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
// iblis: differs the same record under the type names this unit uses
void sub_0000000140442C20(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140442C20
// iblis: differs the same record under the type names this unit uses
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
// iblis: differs the same record under the type names this unit uses
void sub_0000000140379390(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140379390

struct Tables_14044E160
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_14044E160* pDataTables;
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

__forceinline Tables_14044E160* GetTables(unsigned char nVersion)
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

inline int GetStat(D2UnitStrc* pUnit, int nStat)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, pRecord);
}

// The unit's own copy of a skill, or else the highest one an item gives.
inline D2SkillStrc* GetSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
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

inline D2StatListStrc* AddList(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLength)
{
    const int nExpiry = pGame->frame + nLength;
    D2StatListStrc* pList = AllocState(2, nExpiry, pUnit->dwUnitType, pUnit->id);
    if (!pList)
        return nullptr;
    Event(pGame, pUnit, 12, nExpiry, nullptr, 0, 0, 0);
    
    return pList;
}

// A skill's do function: when the unit has mana enough it gives it state 12 for 20 frames, or 7 more when it has the
// state already.
// 0x000000014044E160
int sub_000000014044E160(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pRecord)
        return 0;
    if (sub_00000001404495E0(pUnit, nSkillId) < 0)
        return 0;
    D2SkillStrc* pSkill = GetSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;
    D2StatListStrc* pList = GetStateList(pUnit, 12);
    if (pList)
    {
        const int nExpiry = pGame->frame + 7;
        SetExpiry(pList, nExpiry);
        Event(pGame, pUnit, 12, nExpiry, nullptr, 0, 0, 0);
        sub_0000000140379390(pGame, pUnit, pRecord->nAnimFrame - 1);
        return 1;
    }
    if (pRecord->nMinMana > 0 && GetStat(pUnit, 8) < (pRecord->nMinMana << 8))
        return 0;
    D2StatListStrc* pNew = AddList(pGame, pUnit, 20);
    if (!pNew)
        return 0;
    
    Merge(pUnit, pNew, 1);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pNew, 350, nSkillId, 0);
    sub_0000000140255AD0(pNew, sub_0000000140442C20);
    pNew->nStateId = 12;
    EnableState(pUnit, 12);
    pSkill->nParam1 = 0;
    return 1;
}
