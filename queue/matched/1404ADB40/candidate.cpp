#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x38 - 0x18];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;                 // 0x88
    char unk0x90[0x124 - 0x90];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x28 - 0x24];
    int nMaxSecondDistance;                 // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
};
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0x310 - 0x2D4];
    const unsigned int* pStateMask_310;     // 0x310
    const unsigned int* pStateMask_318;     // 0x318
    char unk0x320[0x410 - 0x320];
    const unsigned int* pAiTable;     // 0x410
    char unk0x418[0xF98 - 0x418];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Record_14006CAE0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
struct Linked_14006CB50
{
    char unk0x00[5];
    unsigned char nFlags;                   // 0x05
};
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x0000000140379B10

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nXPos;
        return 0;
    }
}
__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->nYPos;
        return 0;
    }
}
__forceinline int AITHINK_GetSquaredDistance(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pTarget);
    return sub_0000000140413030(pUnit, nX, nY);
}
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int MONSTERS_GetBaseId(D2UnitStrc* pUnit)
{
    int nId = pUnit->dwClassId;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;
}
inline short MONSTERS_GetValidBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nId = MONSTERS_GetBaseId(pUnit);
    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nId;
}
__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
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
        if (nState < DATATBLS_GetDataTables(pUnit->nVersion)->nStates)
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
inline int UNITS_IsDeadMonster(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 && (pUnit->mode == 0 || pUnit->mode == 12);
}
inline int MONSTERS_HasTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag);
}
// Search callback: counts the living ones of its kind without state 141, and keeps the first weak one and the first plain one in reach.
// 0x00000001404ADB40
int sub_00000001404ADB40(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs)
{
    if (pUnit == pTarget)
        return 0;
    if (!pTarget || pTarget->dwUnitType != 1)
        return 0;
    switch ((short)MONSTERS_GetValidBaseId(pGame, pTarget))
    {
    case 453:
        break;
    default:
        return 0;
    }
    if (UNITS_IsDeadMonster(pTarget) || sub_0000000140379B10(pGame, pUnit, pTarget, true) || STATES_CheckState(pTarget, 141))
        return 0;
    ++pArgs->nCount;
    if (!pArgs->pResult && AITHINK_GetSquaredDistance(pUnit, pTarget) <= pArgs->nMaxDistance && sub_0000000140281450(pTarget) < pArgs->nLifePercent)
        pArgs->pResult = pTarget;
    if (!pArgs->pSecond && AITHINK_GetSquaredDistance(pUnit, pTarget) <= pArgs->nMaxSecondDistance && !MONSTERS_HasTypeFlag(pTarget, 8))
        pArgs->pSecond = pTarget;
    return 0;
}
