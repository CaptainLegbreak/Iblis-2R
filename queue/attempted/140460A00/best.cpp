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
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int nOwnerId;                           // 0x44
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
    char unk0x1B[0x30 - 0x1B];
    struct D2AiControlStrc* pAiControl;     // 0x30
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
    struct StatList* stats;                 // 0x88
    char unk0x90[0xE8 - 0x90];
    int dwOwnerType;                        // 0xE8
    int dwOwnerId;                          // 0xEC
    char unk0xF0[0x124 - 0xF0];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    char unk0x12C[0x1BD - 0x12C];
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
    char unk0x24[0x30 - 0x24];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
};
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
int sub_000000014020FD60(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x000000014020FD60
int sub_00000001403BAC50(D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001403BAC50
int sub_000000014023A4B0(D2UnitStrc* pUnit);   // 0x000000014023A4B0
struct D2DataTablesStrc
{
    char unk0x000[0x2D8];
    const unsigned int* pStateMask_310;     // 0x2D8
    const unsigned int* pStateMask_318;     // 0x2E0
    char unk0x320[0x3D8 - 0x2E8];
    const unsigned int* pAiTable;     // 0x3D8
    char unk0x418[0xF60 - 0x3E0];
    int nMonStatsTxtRecordCount;            // 0xF60
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
int sub_0000000140255A00(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x0000000140255A00
// iblis: differs the caller tests eax, so the result is an int, and the second argument is a mask of states
struct Record_1400670E0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
struct Linked_140067150
{
    char unk0x00[5];
    unsigned char nFlags;                   // 0x05
};
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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
inline int AITHINK_GetSquaredDistance(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int nY = UNITS_GetYPosition(pTarget);
    const int nX = UNITS_GetXPosition(pTarget);
    return sub_00000001403BAC50(pUnit, nX, nY);
}
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int MONSTERS_GetBaseId(D2UnitStrc* pUnit)
{
    int nId = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;
}
inline int MONSTERS_GetValidBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nId = MONSTERS_GetBaseId(pUnit);
    if (nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nId;
}

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pControl = nullptr;
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pControl = pUnit->pMonsterData->pAiControl;
    return pControl;
}

inline int MONSTERS_CheckBaseId(D2GameStrc* pGame, int nBaseId)
{
    if (nBaseId < 0 || nBaseId >= DATATBLS_GetDataTables(pGame->nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nBaseId;
}

// Search callback: the first living ally of one monster kind in reach that nobody leads yet, when this unit has no owner.
// 0x0000000140460A00
D2UnitStrc* sub_0000000140460A00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs)
{
    if (pUnit == pTarget)
        return nullptr;
    if (!pTarget || pTarget->dwUnitType != 1)
        return nullptr;
    if (pTarget->mode == 0 || pTarget->mode == 12)
        return nullptr;
    if (MONSTERS_GetBaseId(pTarget) != MONSTERS_CheckBaseId(pGame, 492))
        return nullptr;
    if (!sub_000000014020FD60(pUnit, pTarget) || STATLIST_GetUnitAlignment(pTarget))
        return nullptr;
    if (pUnit && (pUnit->dwFlagEx & 0x400) && sub_000000014032BC80(pGame, pUnit->dwOwnerType, pUnit->dwOwnerId))
        return nullptr;
    if (MONSTERS_GetAiControl(pTarget)->nOwnerId != -1)
        return nullptr;
    if (AITHINK_GetSquaredDistance(pUnit, pTarget) > pArgs->nMaxDistance)
        return nullptr;
    return pTarget;
}
