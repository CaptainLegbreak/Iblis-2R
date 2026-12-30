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
    char unk0x000[0x298];
    int nStatesTxtRecordCount;                // 0x2D0
    char unk0x2D4[0xE8C];
    int nMissilesTxtRecordCount;              // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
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

void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Record_140180910
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0);
}

// The body of 0x00000001402554A0 for a state that is turned on.
__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetItemsTxtVersion(pUnit))->nStatesTxtRecordCount)
        return;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nItemsTxtVersion;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_0000000140262540(pUnit);
}

struct MissileParams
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
struct Coord
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct Record_1401B7560
{
    char unk0x00[0x68];
    short aSrvMissiles[3];                  // 0x68
};
struct Linked_140067150
{
    char unk0x00[0x5];
    unsigned char nFlags;                  // 0x05
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
int sub_000000014024D2D0(D2UnitStrc* pUnit, int bIncludeDead);   // 0x000000014024D2D0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetFreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, Coord* pCoord, Coord* pOut, int nSize, unsigned int nMask, unsigned int nMask2, int nAdjacent, int nTries, int nArg9);   // 0x0000000140265040
D2UnitStrc* Create(D2GameStrc* pGame, MissileParams* pParams);   // 0x00000001403AEEA0
// iblis: differs the same object under the type this unit uses

inline int MONSTERS_CanBurst(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return 0;
    Linked_140067150* pMonStats2Txt = sub_0000000140067150(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (!pMonStats2Txt)
        return 0;
    return pMonStats2Txt->nFlags & 0x10;
}

// The missile for the size of the corpse.
inline int SKILLS_GetCorpseMissile(D2GameStrc* pGame, D2UnitStrc* pTarget, Record_1401B7560* pSkillsTxt)
{
    if (pTarget->dwUnitType != 1)
        return -1;
    int nMissile = pSkillsTxt->aSrvMissiles[0];
    Linked_140067150* pMonStats2Txt = sub_0000000140067150(pGame->nItemsTxtVersion, pTarget->dwClassId);
    if (!pMonStats2Txt)
        return -1;
    if (pMonStats2Txt->nFlags & 8)
        nMissile = pSkillsTxt->aSrvMissiles[2];
    else if (pMonStats2Txt->nFlags & 4)
        nMissile = pSkillsTxt->aSrvMissiles[1];
    return nMissile;
}

// Turns the corpse that the unit aims at into the skill's missile, chosen by the size of the corpse, on a free place there.
// 0x0000000140424D50
int sub_0000000140424D50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    if (!sub_000000014024D2D0(pTarget, 0))
        return 0;
    if (!MONSTERS_CanBurst(pTarget))
        return 0;
    Coord tCoord;
    tCoord.x = UNITS_GetXPosition(pTarget);
    tCoord.y = UNITS_GetYPosition(pTarget);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom)
        return 0;
    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, tCoord.x, tCoord.y);
    if (!pRoom)
        return 0;
    if (!COLLISION_GetFreeCoordinatesImpl(pRoom, &tCoord, nullptr, 2, 0x1000, 0x1000, 1, 50, 1))
        return 0;
    const int nMissile = SKILLS_GetCorpseMissile(pGame, pTarget, pSkillsTxt);
    if (nMissile < 0 || nMissile >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount)
        return 0;
    MissileParams tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.nX = tCoord.x;
    tParams.nY = tCoord.y;
    tParams.dwFlags = 1;
    tParams.pOwner = pUnit;
    tParams.nMissile = nMissile;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    Create(pGame, &tParams);
    STATES_ToggleStateOn(pTarget, 104);
    STATES_ToggleStateOn(pTarget, 118);
    sub_0000000140262540(pTarget);
    return 1;
}
