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
struct D2UsedSkillStrc
{
    char p00[0x24];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
};
struct D2SkillListStrc
{
    char p00[0x18];
    D2UsedSkillStrc* pUsedSkill;            // 0x18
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
    char p00[0x190];
    int aCalc[4];                           // 0x190
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x00000001402EC000
// iblis: differs the same record under the type names this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
// iblis: differs the same record under the type names this unit uses
void sub_00000001403F75D0(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x00000001403F75D0
// iblis: differs the same record under the type names this unit uses
void sub_000000014032DCA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x000000014032DCA0

struct Tables_1403F79D0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1403F79D0* pDataTables;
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

__forceinline Tables_1403F79D0* GetTables(unsigned char nVersion)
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

inline D2UsedSkillStrc* GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pHolder)
        return nullptr;
    return pUnit->pHolder->pUsedSkill;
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

inline void SetState(D2UnitStrc* pUnit, D2StatListStrc* pList, int nState)
{
    pList->nStateId = nState;
    EnableState(pUnit, nState);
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

// A skill's do function: keeps the frame a monster may use it again, then gives the unit state 12 for 20 frames, or 7
// more when it has the state already.
// 0x00000001403F79D0
int sub_00000001403F79D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pRecord)
        return 0;
    D2UsedSkillStrc* pUsed = GetUsedSkill(pUnit);
    D2_ASSERT(pUsed);
    if (pUnit->dwUnitType == 1)
    {
        int nLength = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->aCalc[1], nSkillId, nSkillLevel);
        if (nLength < 1)
            nLength = 1;
        pUsed->nParam2 = pGame->frame + nLength;
    }
    D2StatListStrc* pList = GetStateList(pUnit, 12);
    if (!pList)
    {
        const int nFrame = pGame->frame;
        D2StatListStrc* pNew = AllocState(2, nFrame + 20, pUnit->dwUnitType, pUnit->id);
        if (!pNew)
            return 0;
        Event(pGame, pUnit, 12, nFrame + 20, nullptr, 0, 0, 0);
        Merge(pUnit, pNew, 1);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pNew, 350, nSkillId, 0);
        sub_0000000140255AD0(pNew, sub_00000001403F75D0);
        pNew->nStateId = 12;
        EnableState(pUnit, 12);
        return 1;
    }
        const int nExpiry = pGame->frame + 7;
        SetExpiry(pList, nExpiry);
        Event(pGame, pUnit, 12, nExpiry, nullptr, 0, 0, 0);
        sub_000000014032DCA0(pGame, pUnit, 8);
        return 1;
}
