#include "D2Assert.h"

struct D2UnitStrc;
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
    char p70[0x10];
    void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);   // 0x80
    char p88[0x8];
    D2StatListStrc* first;                  // 0x90
    D2StatListStrc* second;                 // 0x98
};
struct D2GameStrc;
struct UnitEvent
{
    unsigned char type;                    // 0x00
    char p01[0x37];
    UnitEvent* pRoomNext;                   // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x48];
    D2GameStrc* pUnkD8;                      // 0xD8
    char pE0[0x48];
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x1C];
    UnitEvent* pEventList;                 // 0x148
    char p150[0x6D];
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
D2StatListStrc* sub_000000014020ECB0(D2UnitStrc* pUnit, int nState, int nKey, int nValue1, int nValue2, int nValue3);   // 0x000000014020ECB0
// iblis: differs the same record under the type names this unit uses
D2StatListStrc* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
// iblis: differs the same record under the type names this unit uses
void sub_0000000140348300(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140348300
// iblis: differs the same record under the type names this unit uses
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140363150
// iblis: differs the same record under the type names this unit uses
void EVENT_SetEvent(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, int nArg1, int nArg2, int nArg3);   // 0x00000001402EC310
// iblis: differs the same record under the type names this unit uses
struct Game;
void sub_00000001402EB5B0(Game* pUnkD8, UnitEvent* pUnit);   // 0x00000001402EB5B0

struct Tables_140348420
{
    char p00[0x298];
    int nStates;                            // 0x298
};
struct D2DataTablesSlotStrc
{
    Tables_140348420* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Record_140180910
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
    char p13[0x29];
    unsigned char bPerSource;               // 0x3C
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

__forceinline Tables_140348420* GetTables(unsigned char nVersion)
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

inline D2StatListStrc* GetStateList(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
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

inline bool IsPerSource(unsigned char nVersion, int nState)
{
    Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
    return pRecord && pRecord->bPerSource;
}

inline int GetBaseStat(D2StatListStrc* pList, unsigned char nVersion, int nStat)
{
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pList, nStat << 16, pRecord);
}

inline void EVENT_RemoveEvents(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, int type)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEventList; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pRoomNext;
        if (pEvent->type == type)
            sub_00000001402EB5B0(reinterpret_cast<Game*>(pUnkD8), pEvent);
    }
}

inline int GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

inline void SUNIT_ResetAiEvent(D2GameStrc* pUnkD8, D2UnitStrc* pUnit)
{
    if (GetUnitType(pUnit) == 1)
    {
    EVENT_RemoveEvents(pUnkD8, pUnit, 3);
    EVENT_SetEvent(pUnkD8, pUnit, 3, pUnkD8->frame + 1, 0, 0, 0);
    }
}

inline void STATLIST_SetCallback(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*))
{
    if (pList)
        pList->pfnRemove = pfnRemove;
}

// Poisons a unit: makes the list that takes nAmount of its life away for nLength frames, or replaces what the list it
// has already does when that is weaker.
// 0x0000000140348420
void sub_0000000140348420(D2UnitStrc* pSource, D2UnitStrc* pUnit, int nAmount, int nLength, int nSkillId, int nSkillLevel, int nSourceId)
{
    if (nLength <= 0 || nAmount <= 0)
        return;
    D2_ASSERT(pSource);
    D2GameStrc* pUnkD8 = pSource->pUnkD8;
    D2StatListStrc* pList;
    if (IsPerSource(pUnkD8->nItemsTxtVersion, 2))
        pList = sub_000000014020ECB0(pUnit, 2, pSource->id, nSkillId, nSkillLevel, nSourceId);
    else
        pList = GetStateList(pUnit, 2);
    SUNIT_ResetAiEvent(pUnkD8, pUnit);
    const int nExpiry = pUnkD8->frame + nLength;
    if (!pList)
    {
        EnableState(pUnit, 2);
        pList = FOG_AllocPool(2, nExpiry, pSource->dwUnitType, pSource->id);
        pList->nSkillId = nSkillId;
        pList->nSkillLevel = nSkillLevel;
        pList->nSourceId = nSourceId;
        EVENT_SetEvent(pUnkD8, pUnit, 12, nExpiry, 0, 0, 0);
        STATLIST_SetStatValue(pUnkD8->nItemsTxtVersion, pList, 74, -nAmount, 0);
        pList->nStateId = 2;
        if (IsPerSource(pUnkD8->nItemsTxtVersion, 2))
            STATLIST_SetCallback(pList, sub_0000000140348300);
        else
            STATLIST_SetCallback(pList, SKILLS_RemoveStateAndRefreshPassives);
        Merge(pUnit, pList, 1);
    }
    else
    {
        if (-GetBaseStat(pList, pUnkD8->nItemsTxtVersion, 74) > nAmount)
            return;
        SetExpiry(pList, nExpiry);
        EVENT_SetEvent(pUnkD8, pUnit, 12, nExpiry, 0, 0, 0);
        STATLIST_SetStatValue(pUnkD8->nItemsTxtVersion, pList, 74, -nAmount, 0);
    }
}
