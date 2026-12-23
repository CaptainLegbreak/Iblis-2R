#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2MonsterRegionStrc
{
    char unk0x000[0x2DC];
    int nCount;                             // 0x2DC
};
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
    char unk0x174[0x5C];
    D2MonsterRegionStrc* aMonsterRegions[1024];  // 0x1D0
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
    int dwTargetType;                       // 0x78
    int dwTargetId;                         // 0x7C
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
    char unk0x08[0x28];
    unsigned char nTypeFlags;               // 0x30
    char unk0x31[0x7];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
    char unk0x48[0x2C];
    int nRegion;                            // 0x74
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
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0x3C];
    const unsigned int* pStateMask310;      // 0x310
    const unsigned int* pStateMask318;      // 0x318
    char unk0x320[0xF48];
    int nOverlayTxtRecordCount;             // 0x1268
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

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

struct Record_1401B7560
{
    char unk0x00[0x6E];
    short nOverlay;                         // 0x6E
};
struct Room_1402AB0A0;
struct D2ActiveRoomStrc;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
int sub_000000014029D720(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x000000014029D720
int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
void sub_0000000140453320(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit);   // 0x0000000140453320
int SKILLS_ResurrectUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140479140
int sub_0000000140493E10(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140493E10

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return false;
    if (pStatList->dwFlags >= 0)
        return false;
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30)[nState >> 5] & (1u << (nState & 31));
}

inline int UNITS_CheckStateMask318(D2UnitStrc* pUnit)
{
    return sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pStateMask318);
}

inline int UNITS_CheckStateMask310(D2UnitStrc* pUnit)
{
    return sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->pStateMask310);
}

inline void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    pPath->pTargetUnit = pTarget;
    pPath->dwTargetType = pTarget->dwUnitType;
    pPath->dwTargetId = pTarget->dwUnitId;
}

inline bool MONSTERS_HasTypeFlag2(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & 2);
}

inline int MONSTERS_GetRegion(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nRegion;
    return 0;
}

inline void MONSTERS_Convert(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!MONSTERS_HasTypeFlag2(pTarget))
    {
        D2MonsterRegionStrc* pRegion = pGame->aMonsterRegions[MONSTERS_GetRegion(pTarget)];
        if (STATLIST_GetUnitAlignment(pTarget) == 0 && pRegion)
            ++pRegion->nCount;
    }
    sub_0000000140453320(pGame, pUnit, pTarget);
}

// Brings a dead monster back where nothing stands in its way; for a monster with state 207 on the good side it then changes sides.
// 0x00000001404793B0
int sub_00000001404793B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    pUnit->dwFlagEx |= 0x40;
    if (pTarget->dwUnitType != 1)
        return 0;
    if (pTarget->dwAnimMode != 0 && pTarget->dwAnimMode != 12)
        return 0;
    if (UNITS_CheckStateMask318(pTarget))
        return 0;
    if (UNITS_CheckStateMask310(pTarget))
        return 0;
    const int nX = UNITS_GetXPosition(pTarget);
    const int nY = UNITS_GetYPosition(pTarget);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    if (!pRoom)
        return 0;
    if (sub_00000001402ABEC0(reinterpret_cast<Room_1402AB0A0*>(pRoom), nX, nY, PATH_GetUnitCollisionPattern(pTarget), pTarget->dwUnitType == 0 ? 0x1C09 : 0x3C01))
        return 0;
    UNITS_SetTargetUnit(pUnit, pTarget);
    SKILLS_ResurrectUnit(pGame, pTarget);
    if (pTarget->dwUnitType == 1)
    {
        const int nMode = sub_0000000140493E10(pGame, pTarget);
        ModeChange tModeChange;
        sub_00000001403E5120(pTarget, nMode, &tModeChange);
        sub_0000000140493E10(pGame, pTarget);
        sub_00000001403E4A40(pGame, &tModeChange, nMode != 14);
        if (pUnit->dwUnitType == 1 && STATES_CheckState(pUnit, 207) && STATLIST_GetUnitAlignment(pUnit) == 2)
            MONSTERS_Convert(pGame, pUnit, pTarget);
    }
    if (pSkillsTxt->nOverlay >= 0 && pSkillsTxt->nOverlay < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nOverlayTxtRecordCount)
        UNITS_SetOverlay(pTarget, pSkillsTxt->nOverlay);
    return 1;
}
