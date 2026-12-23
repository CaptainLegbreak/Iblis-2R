#include "D2Assert.h"
#include <string.h>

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
    char unk0x08[0x40];
    int nFlags48;                           // 0x48
    char unk0x4C[0x38];
    float fDirection;                       // 0x84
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
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pPrevious;              // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pLastList;              // 0xD0
    D2StatListStrc* pMyLastList;            // 0xD8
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
    int dwAnimMode;                         // 0x00C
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
    char unk0x0000[0x1160];
    int nMissilesTxtRecordCount;            // 0x1160
    char unk0x1164[0x8C];
    int nRecords_11F0;                      // 0x11F0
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

struct Record_1401B7560
{
    char unk0x00[0x68];
    short nSrvMissile;                      // 0x68
};
struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char unk0x48[0x14];
    int nFrames;                            // 0x5C
    char unk0x60[0x8];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    int nField78 = 0;                       // 0x78
    char unk0x7C[0x10];
    bool bField8C = false;                  // 0x8C
    int nField90 = 0;                       // 0x90
};
struct D2ActiveRoomStrc;
struct StatList;
struct StatRecord;
extern const signed char g_0000000141728C60[];   // 0x0000000141728C60
extern const unsigned char g_0000000141728C80[];   // 0x0000000141728C80
extern const signed char g_0000000141728CC0[];   // 0x0000000141728CC0
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

__forceinline int STATLIST_GetBaseStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pStatList = pStats->pLastList; pStatList; pStatList = pStatList->pPrevious)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    for (D2StatListStrc* pStatList = pStats->pMyLastList; pStatList; pStatList = pStatList->pPrevious)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    return nullptr;
}

inline int PATH_HasFlag8(const D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0;
    return pPath->nFlags48 & 8;
}

inline unsigned char UNITS_GetPathDirection(const D2DynamicPathStrc* pPath)
{
    const unsigned char aOffsets[8] = { 10, 8, 22, 20, 18, 16, 14, 12 };
    return aOffsets[g_0000000141728C80[static_cast<unsigned char>(static_cast<int>(pPath->fDirection))]];
}

// Launches the missile of the skill behind the unit's state 22 from beside the unit, while its path has the flag 8; the point lies one step
// along the unit's direction and the missile goes two steps on.
// 0x000000014047CA20
D2UnitStrc* sub_000000014047CA20(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2MissileStrc tParams;
    D2UnitStrc* pMissile = nullptr;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (PATH_HasFlag8(pPath))
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 22);
        if (!pStatList)
            return nullptr;
        const int nSkillId = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 350, 0);
        int nSkillLevel = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 351, 0);
        const int nCastId = STATLIST_GetBaseStatValue(pGame->nItemsTxtVersion, pStatList, 202, 0);
        if (nSkillId <= 0 || nSkillId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nRecords_11F0)
            return nullptr;
        if (nSkillLevel < 0)
            nSkillLevel = 1;
        Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
        if (!pSkillsTxt)
            return nullptr;
        const int nMissile = pSkillsTxt->nSrvMissile;
        if (nMissile < 0 || nMissile >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount)
            return nullptr;
        const unsigned char nDirection = UNITS_GetPathDirection(pPath);
        const int nOffsetX = g_0000000141728C60[nDirection];
        const int nOffsetY = g_0000000141728CC0[nDirection];
        const int nUnitX = UNITS_GetXPosition(pUnit);
        const int nUnitY = UNITS_GetYPosition(pUnit);
        const int nX = nUnitX + nOffsetX;
        const int nY = nUnitY + nOffsetY;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
        memset(&tParams, 0, sizeof(tParams));
        tParams.dwFlags = 0x21;
        tParams.pOwner = pUnit;
        tParams.nX = nX;
        tParams.nY = nY;
        tParams.nTargetX = nX + 2 * nOffsetX;
        tParams.nTargetY = nY + 2 * nOffsetY;
        tParams.nVelocity = 3;
        tParams.nSkill = nSkillId;
        tParams.nSkillLevel = nSkillLevel;
        tParams.nCastId = nCastId;
        tParams.nMissile = nMissile;
        pMissile = Create(pGame, &tParams);
    }
    return pMissile;
}
