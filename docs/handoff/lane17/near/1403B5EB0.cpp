#include "D2Assert.h"
#define PARAM D2UnitStrc*

struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    int nStateId;                           // 0x20
    float fExpiry;                          // 0x24
    char p28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* pFirst;                 // 0xD0
    D2StatListStrc* pSecond;                // 0xD8
};
struct D2MonsterDataStrc
{
    char p00[0x1A];
    unsigned char nTypeFlags;               // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char p0C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char p18[0x70];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x94];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x170];
    int nFrame;                             // 0x170
};
struct Record_14006CAE0
{
    char p00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
};
struct SlotState_1403E5120
{
    int nSlot;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned char nState;                   // 0x20
    unsigned char bDone;                    // 0x21
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nId);   // 0x0000000140254A60
D2StatListStrc* sub_0000000140253420(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void sub_0000000140253E30(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x00000001403AEE60
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc* pGame, SlotState_1403E5120* pState, int nArg);   // 0x00000001403E4A40

struct Tables_1403B5EB0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1403B5EB0* pDataTables;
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

__forceinline Tables_1403B5EB0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int HasFlag(Record_14006CAE0* pRecord)
{
    if (!pRecord)
        return 0;
    return pRecord->nFlags3C & 0x40;
}

inline int HasFlag2(D2UnitStrc* pUnit)
{
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3C & 0x40;
}

inline int IsMonster(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 1;
}
inline bool IsMonster2(D2UnitStrc* pUnit)
{
    if (!pUnit) return false; return pUnit->dwUnitType == 1;
}
inline int IsMonster3(D2UnitStrc* pUnit)
{
    if (!pUnit) return 0; if (pUnit->dwUnitType != 1) return 0; return 1;
}
inline int GetType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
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

inline int CheckState(PARAM pUnit, int nState)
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
    pList->fExpiry = float(nFrame);
}

// Stuns a monster for 100 frames: puts it in state 21, sets the event that ends it and starts its mode 1.
// 0x00000001403B5EB0
void sub_00000001403B5EB0(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pUnit)
{
    if (CheckState(pUnit, 54)) return; if (!IsMonster(pUnit)) return;
    if (pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & 8)) return;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId); if (HasFlag(pRecord)) return;
    D2StatListStrc* pList = sub_0000000140254A60(pUnit, 100);
    const int nExpiry = pGame->nFrame + 100;
    if (!pList)
    {
        pList = sub_0000000140253420(2, nExpiry, pUnit->dwUnitType, pUnit->dwUnitId);
        if (pList)
        {
            sub_0000000140336310(pGame, pUnit, 12, nExpiry, nullptr, 0, 0, 0);
            pList->nStateId = 21;
            sub_0000000140255AD0(pList, SKILLS_RemoveStateAndRefreshPassives);
            sub_0000000140253E30(pUnit, pList, 1);
            EnableState(pUnit, 21);
        }
    }
    else
    {
        SetExpiry(pList, nExpiry);
        sub_0000000140336310(pGame, pUnit, 12, nExpiry, nullptr, 0, 0, 0);
    }
    SlotState_1403E5120 tState;
    sub_00000001403E5120(pUnit, 1, &tState);
    sub_00000001403E4A40(pGame, &tState, 1);
    pUnit->dwFlags &= ~1u;
}
