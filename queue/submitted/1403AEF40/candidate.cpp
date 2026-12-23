#include "D2Assert.h"

// SKILLS_ApplyStateEffect (1.14d 0x0056E970 in Source/D2Game/SKILLS/Skills.cpp, body from Iblis-Codex), D2R form:
// the data-table set comes from the curse's source unit, the record getters take it first.

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x170];
    int frame;                              // 0x170
};
struct D2StatListStrc
{
    char p000[0x1C];
    int nFlags;                             // 0x01C
    int nState;                             // 0x020
    float fDelay;                           // 0x024
    int nId;                                // 0x028
    int nParam2C;                            // 0x02C
    char p030[0x38];
    D2StatListStrc* pNext;                  // 0x068
    char p070[0x60];
    D2StatListStrc* first;               // 0x0D0
    char p0D8[0xA58];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x7C];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0xDD];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
    char p2D4[0x124];
    const unsigned int* pExpStateMask;      // 0x3F8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern int g_dwBitMasks[];   // 0x000000014165ABB0

typedef void (*StateRemoveFunc)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    StateRemoveFunc pStateRemoveCallback;   // 0x28
};

struct Record_1401B75D0
{
    char p00[0x10];
    unsigned char nFlags;                 // 0x10
};
struct Record_14006CAE0
{
    char p00[0x3D];
    unsigned char nFlags3D;                 // 0x3D
};
struct MonsterStats
{
    char p00[0x5];
    unsigned char flags;                  // 0x05
};
struct StatRecord;

Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
MonsterStats* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
unsigned int sub_000000014029D7D0(unsigned char nVersion, int nIndex);   // 0x000000014029D7D0
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects under the type names this unit uses
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int nParam, int nExtra, int nFlags);   // 0x0000000140336780
// iblis: differs the same objects under the type names this unit uses
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same objects under the type names this unit uses
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140253270
// iblis: differs the same objects under the type names this unit uses
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
// iblis: differs the same objects under the type names this unit uses
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void sub_0000000140255AD0(D2StatListStrc* pList, StateRemoveFunc pfnRemove);   // 0x0000000140255AD0
// iblis: differs the same objects under the type names this unit uses
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x00000001403AEE60
// iblis: differs the callback takes the data version first, as 0x00000001403AEE60 is defined

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline unsigned char GetVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int GetId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

inline int UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStat << 16) | nLayer, pRecord);
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

inline D2StatListStrc* FindStatListByFlag(D2StatListStrc* pStatList, int nFlag)
{
    while (pStatList)
    {
        if (pStatList->nFlags & nFlag)
            return pStatList;
        pStatList = pStatList->pNext;
    }
    return nullptr;
}

inline D2StatListStrc* GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return nullptr;
    return FindStatListByFlag(pStatList->first, nFlag);
}

inline int GetState(D2StatListStrc* pStatList)
{
    if (!pStatList)
        return 0;
    return pStatList->nState;
}

inline void SetExpiry(D2StatListStrc* pStatList, int nFrame)
{
    if (nFrame > 0)
        pStatList->nFlags |= 2;
    pStatList->fDelay = static_cast<float>(nFrame);
}

inline int CheckStateMaskExp(unsigned char nVersion, int nState)
{
    if (nState >= 0 && nState < GetTables(nVersion)->nStates)
        return GetTables(nVersion)->pExpStateMask[nState >> 5] & g_dwBitMasks[nState & 31];
    return 0;
}

// 0x00000001403AEF40
D2StatListStrc* sub_00000001403AEF40(D2CurseStrc* pCurse)
{
    D2UnitStrc* pTarget = pCurse->pTarget;
    D2_ASSERT(pTarget);
    D2GameStrc* pGame = pTarget->pUnkD8;
    const int nState = pCurse->nState;
    const unsigned char nVersion = GetVersion(pCurse->pUnit);
    Record_1401B75D0* pStatesTxtRecord = sub_00000001401B75D0(nVersion, nState);
    if (!pStatesTxtRecord)
        return nullptr;

    if (pTarget->dwUnitType == 1)
    {
        Record_14006CAE0* pMonStatsTxtRecord = sub_000000014006CAE0(nVersion, pTarget->dwClassId);
        if (!pMonStatsTxtRecord || (pMonStatsTxtRecord->nFlags3D & 1))
            return nullptr;
        MonsterStats* pMonStats2TxtRecord = sub_000000014006CB50(nVersion, pTarget->dwClassId);
        if (!pMonStats2TxtRecord || !(pMonStats2TxtRecord->flags & 2))
            return nullptr;
    }

    const int bCurse = sub_000000014029D7D0(nVersion, nState);
    if (bCurse)
    {
        const int nResistance = UnitGetStatValue(pTarget, 109, 0);
        if (nResistance >= 100)
            return nullptr;
        if (nResistance)
        {
            const int nDuration = pCurse->nDuration;
            pCurse->nDuration = nDuration - ApplyRatio(nDuration, nResistance, 100);
        }
        if (CheckState(pTarget, 57))
            return nullptr;
    }

    unsigned int nFlags = 0;
    D2StatListStrc* pStatList;
    if (bCurse)
    {
        nFlags = 0x20;
        pStatList = GetStatListFromUnitAndFlag(pTarget, 0x20);
    }
    else
    {
        pStatList = sub_0000000140254A60(pTarget, nState);
    }

    if (pStatList)
    {
        if (GetState(pStatList) == pCurse->nState && pCurse->nSkill == pStatList->nId)
        {
            const int nSkillLevel = pStatList->nParam2C;
            if (pCurse->nSkillLevel == nSkillLevel)
            {
                if (pCurse->nDuration)
                {
                    const int nExpireFrame = pGame->frame + pCurse->nDuration;
                    SetExpiry(pStatList, nExpireFrame);
                    EVENT_SetEvent(pGame, pTarget, 12, nExpireFrame, 0, 0, 0);
                }
                return pStatList;
            }
            if (pCurse->nSkillLevel < nSkillLevel)
                return nullptr;
        }
        sub_0000000140252850(GetVersion(pTarget), pStatList);
        if (pStatList->nFlags >= 0)
            STATLIST_FreeStatList(nVersion, pStatList);
    }

    sub_00000001402AA2B0(pTarget);
    sub_000000014029D1C0(pTarget, nState, 1);

    int nExpireFrame = 0;
    if (pCurse->nDuration)
    {
        nExpireFrame = pGame->frame + pCurse->nDuration;
        nFlags |= 2;
        EVENT_SetEvent(pGame, pCurse->pTarget, 12, nExpireFrame, 0, 0, 0);
    }
    if (CheckStateMaskExp(nVersion, nState))
        nFlags |= 0x800;
    if (pStatesTxtRecord->nFlags & 2)
        nFlags |= 8;

    pStatList = AllocState(nFlags, nExpireFrame, GetType(pCurse->pUnit), GetId(pCurse->pUnit));
    if (pStatList)
        pStatList->nState = nState;
    pStatList->nId = pCurse->nSkill;
    pStatList->nParam2C = pCurse->nSkillLevel;
    if (pCurse->nStat != -1)
        STATLIST_SetStatValue(nVersion, pStatList, pCurse->nStat, pCurse->nStatValue, 0);
    Merge(pTarget, pStatList, 1);
    sub_0000000140255AD0(pStatList, !pCurse->pStateRemoveCallback ? SKILLS_RemoveStateAndRefreshPassives : pCurse->pStateRemoveCallback);
    return pStatList;
}
