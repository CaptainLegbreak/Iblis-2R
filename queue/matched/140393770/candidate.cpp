#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x10];
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nSourceId;                          // 0x18
    int nFlags;                             // 0x1C
    int nStateId;                           // 0x20
    float fDelay;                           // 0x24
    char p28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* first;                  // 0xD0
    D2StatListStrc* second;                 // 0xD8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x98];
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
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(D2StatListStrc* pStatList, int nKey, Record_1400F94C0* pRecord);   // 0x0000000140250EA0
// iblis: differs the same record under the type names this unit uses
D2StatListStrc* sub_0000000140254AF0(D2UnitStrc* pUnit, int nState, int nKey, int nValue1, int nValue2, int nValue3);   // 0x0000000140254AF0
// iblis: differs the same record under the type names this unit uses
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the list hands its callback four values, and the callers here give it functions that take them
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
// iblis: differs the same record under the type names this unit uses
void sub_0000000140393600(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140393600
// iblis: differs the same record under the type names this unit uses
void sub_0000000140393720(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140393720
// iblis: differs the same record under the type names this unit uses
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, int nArg1, int nArg2, int nArg3);   // 0x0000000140336780
// iblis: differs the same record under the type names this unit uses
bool sub_00000001403367C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, unsigned int nFrame);   // 0x00000001403367C0
// iblis: differs the same record under the type names this unit uses

struct Tables_140393770
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_140393770* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct Record_1401B75D0
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
    char p13[0x29];
    unsigned char bPerSource;               // 0x3C
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline Tables_140393770* GetTables(unsigned char nVersion)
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
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (pStats->nFlags >= 0)
        return nullptr;
    if (!nState)
        return nullptr;
    for (D2StatListStrc* pList = pStats->first; pList; pList = pList->pNext)
        if (pList->nStateId == nState)
            return pList;
    for (D2StatListStrc* pList = pStats->second; pList; pList = pList->pNext)
        if (pList->nStateId == nState)
            return pList;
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

inline unsigned char IsPerSource(unsigned char nVersion, int nState)
{
    Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
    if (!pRecord)
        return 0;
    return pRecord->bPerSource;
}

inline int GetBaseStat(D2StatListStrc* pList, unsigned char nVersion, int nStat)
{
    Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(pList, nStat << 16, pRecord);
}

// Poisons a unit: makes the list that takes nAmount of its life away for nLength frames, or replaces what the list it
// has already does when that is weaker.
// 0x0000000140393770
void sub_0000000140393770(D2GameStrc* pGame, unsigned int nSourceUnitId, int nSourceType, D2UnitStrc* pUnit, int nAmount, int nLength, int nSkillId, int nSkillLevel, int nSourceId)
{
    if (nLength <= 0)
        return;
    if (nAmount <= 0)
        return;
    D2_ASSERT(pGame);
    D2_ASSERT(pUnit);
    D2StatListStrc* pList = nullptr;
    if (IsPerSource(pGame->nItemsTxtVersion, 2))
        pList = sub_0000000140254AF0(pUnit, 2, nSourceUnitId, nSkillId, nSkillLevel, nSourceId);
    else
        pList = GetStateList(pUnit, 2);
    if (pUnit->dwUnitType == 1)
        sub_00000001403367C0(pGame, pUnit, pUnit->dwClassId, pGame->frame + 1);   // the third one is not read; the original does not show what it was
    const int nExpiry = pGame->frame + nLength;
    if (!pList)
    {
        EnableState(pUnit, 2);
        pList = AllocState(2, nExpiry, nSourceType, nSourceUnitId);
        pList->nSkillId = nSkillId;
        pList->nSkillLevel = nSkillLevel;
        pList->nSourceId = nSourceId;
        EVENT_SetEvent(pGame, pUnit, 12, nExpiry, 0, 0, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 74, -nAmount, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 84, pGame->frame, 0);
        pList->nStateId = 2;
        sub_0000000140255AD0(pList, !IsPerSource(pGame->nItemsTxtVersion, 2) ? sub_0000000140393720 : sub_0000000140393600);
        Merge(pUnit, pList, 1);
    }
    else
    {
        if (-GetBaseStat(pList, pGame->nItemsTxtVersion, 74) > nAmount)
            return;
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 84, pGame->frame, 0);
        SetExpiry(pList, nExpiry);
        EVENT_SetEvent(pGame, pUnit, 12, nExpiry, 0, 0, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 74, -nAmount, 0);
    }
}
