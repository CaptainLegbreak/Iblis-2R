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
struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x48];
    D2GameStrc* pGame;                      // 0xD8
    char pE0[0x48];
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
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(D2StatListStrc* pStatList, int nKey, Record_1400DD5D0* pRecord);   // 0x000000014020BB00
// iblis: differs the same record under the type names this unit uses
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the list hands its callback four values, and the callers here give it functions that take them
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
// iblis: differs the same record under the type names this unit uses
void sub_0000000140393E10(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140393E10
// iblis: differs the same record under the type names this unit uses
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, int nArg1, int nArg2, int nArg3);   // 0x00000001402EC310
// iblis: differs the same record under the type names this unit uses
bool sub_00000001402EC310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, unsigned int nFrame);   // 0x00000001402EC310
// iblis: differs the same record under the type names this unit uses

struct Tables_140348930
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_140348930* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140180910
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

__forceinline Tables_140348930* GetTables(unsigned char nVersion)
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
                Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_0000000140262540(pUnit);
    }
}

inline void SetExpiry(D2StatListStrc* pList, int nFrame)
{
    if (nFrame > 0)
        pList->nFlags |= 2;
    pList->fDelay = float(nFrame);
}

inline int GetBaseStat(D2StatListStrc* pList, unsigned char nVersion, int nStat)
{
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pList, nStat << 16, pRecord);
}

inline D2GameStrc* GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pGame;
}

// Burns a unit: makes the list that takes nAmount of its life away for nLength frames, or replaces what the list it
// has already does when that is weaker.
// 0x0000000140348930
void sub_0000000140348930(D2UnitStrc* pSource, D2UnitStrc* pUnit, int nAmount, int nLength)
{
    if (nLength > 0 && nAmount > 0) {} else return;
    D2StatListStrc* pList = nullptr; D2_ASSERT(pUnit); pList = GetStateList(pUnit, 115); D2GameStrc* pGame = GetGame(pSource);
    if (pUnit->dwUnitType == 1)
        sub_00000001402EC310(pGame, pUnit, pUnit->dwClassId, pGame->frame + 1);   // the third one is not read; the original does not show what it was
    nLength += pGame->frame;
    if (!pList)
    {
        EnableState(pUnit, 115);
        pList = AllocState(2, nLength, pSource->dwUnitType, pSource->id);
        EVENT_SetEvent(pGame, pUnit, 12, nLength, 0, 0, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 74, -nAmount, 0);
        if (pList)
        {
            STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 84, pGame->frame, 0);
            pList->nStateId = 115;
        }
        sub_0000000140255AD0(pList, sub_0000000140393E10);
        Merge(pUnit, pList, 1);
    }
    else
    {
        if (-GetBaseStat(pList, pGame->nItemsTxtVersion, 74) > nAmount)
            return;
        SetExpiry(pList, nLength);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 84, pGame->frame, 0);
        EVENT_SetEvent(pGame, pUnit, 12, nLength, 0, 0, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 74, -nAmount, 0);
    }
}
