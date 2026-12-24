#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0xF98];
    int nMonStatsTxtRecordCount;            // 0x0F98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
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
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct Record_14006CAE0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
struct AiTargetArgs_14048B040
{
    D2UnitStrc* pNearest;                   // 0x00
    D2UnitStrc* pNearestToOwner;            // 0x08
    D2UnitStrc* pSpecial;                   // 0x10
    int nDistance;                          // 0x18
    int nOwnerDistance;                     // 0x1C
    char unk0x20[0x8];
    D2UnitStrc* pOwner;                     // 0x28
    int nField30;                           // 0x30
    int nNear;                              // 0x34
    int nNearOwner;                         // 0x38
    int nMinions;                           // 0x3C
    int nInRange;                           // 0x40
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_0000000140256520(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140256520
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
int sub_000000014048AF60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014048AF60

inline int MONSTERS_GetBaseId(unsigned char nVersion, int nMonsterId)
{
    const Record_14006CAE0* pMonStats = sub_000000014006CAE0(nVersion, nMonsterId);
    if (pMonStats)
        return pMonStats->nBaseId;
    return nMonsterId;
}

inline int MONSTERS_GetValidBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return -1;
    const int nBaseId = MONSTERS_GetBaseId(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (nBaseId < 0 || nBaseId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nBaseId;
}

inline bool UNITS_IsDead(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// Looks over one unit near a monster: counts what is close and keeps the nearest targets.
// 0x000000014048B040
int sub_000000014048B040(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, AiTargetArgs_14048B040* pArgs)
{
    if (pUnit == pTarget || !pTarget || (pTarget->dwFlagEx & 0x10000) || UNITS_IsDead(pTarget))
        return 0;
    if (pTarget->dwUnitType == 1 && sub_0000000140256520(pUnit, pTarget))
    {
        switch (static_cast<short>(MONSTERS_GetValidBaseId(pGame, pTarget)))
        {
        case 410:
        case 411:
        case 412:
        case 413:
        case 415:
        case 416:
            ++pArgs->nMinions;
            return 0;
        }
    }
    if (!(pTarget->dwFlagEx & 4) || !sub_0000000140379B10(pGame, pUnit, pTarget, true))
        return 0;
    if (pArgs->pOwner)
    {
        const int nDistance = sub_0000000140413030(pArgs->pOwner, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget));
        if (nDistance <= 100)
            ++pArgs->nNearOwner;
        if (nDistance < pArgs->nOwnerDistance)
        {
            pArgs->pNearestToOwner = pTarget;
            pArgs->nOwnerDistance = nDistance;
        }
    }
    const int nDistance = sub_0000000140413030(pUnit, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget));
    if (nDistance <= 1024)
    {
        ++pArgs->nInRange;
        if (nDistance <= 100)
            ++pArgs->nNear;
        if (nDistance < pArgs->nDistance)
        {
            pArgs->pNearest = pTarget;
            pArgs->nDistance = nDistance;
        }
        if (sub_000000014048AF60(pUnit, pTarget))
            pArgs->pSpecial = pTarget;
    }
    return 0;
}
