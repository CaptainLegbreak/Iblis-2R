#include "D2Assert.h"

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; D2CoordStrc tCoord; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkill; char pad0E[0x32]; unsigned dwFlags; };
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    int dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;    // 0x10
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char pad40[0xA8];
    int nOwnerType;                     // 0xE8
    int nOwnerId;                       // 0xEC
    char padF0[0x34];
    unsigned dwFlagEx;                  // 0x124
    unsigned secondaryFlags;            // 0x128
};
struct D2LevelStrc { char pad00[0x1F8]; int nLevelId; };
struct D2RoomExStrc { char pad00[0x90]; D2LevelStrc* pLevel; };
struct D2ActiveRoomStrc { char pad00[0x18]; D2RoomExStrc* pRoomEx; };
struct Record14029FB60 { char pad00[0xE]; unsigned char nTeleportMode; };
struct Record_1401B7560;

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_000000014023BDE0(D2UnitStrc* unit, int a, int b, int c);   // 0x000000014023BDE0
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
void SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014032EF00
int sub_000000014039FEB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014039FEB0

static __forceinline D2UnitStrc* UNITS_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

static __forceinline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

static __forceinline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        if (pUnit->mode == 0 || pUnit->mode == 17)
            return 1;
        return 0;
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 12)
            return 1;
        return 0;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}

static __forceinline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (D2DynamicPathStrc* pPath = pUnit->pDynamicPath)
        {
            pCoord->nX = pPath->wPosX;
            pCoord->nY = pPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

static __forceinline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
}

static __forceinline int DATATBLS_GetSkillsTxtCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return *(const int*)((const char*)g_aDataTables[nVersion].pDataTables + 0x11B8);
}

static __forceinline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pRoomEx->pLevel->nLevelId;
}

// 0x00000001403A59A0
int sub_00000001403A59A0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    D2UnitStrc* pOwner = UNITS_GetOwner(pGame, pMissile);
    if (UNITS_IsDead(pOwner))
        return 1;

    D2CoordStrc tCoord;
    UNITS_GetCoords(pMissile, &tCoord);

    if (pMissile->dwUnitType != 3 || !pMissile->pMissileData || !(pMissile->pMissileData->dwFlags & 0x40000))
    {
        Record14029FB60* pLevelRecord = sub_0000000140257E10(pGame->nVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pMissile)));
        if (pLevelRecord && pLevelRecord->nTeleportMode)
        {
            if (pLevelRecord->nTeleportMode == 2 && sub_000000014023BDE0(pOwner, tCoord.nX, tCoord.nY, 0x804))
                return 1;

            int nSkill = MISSILE_GetSkill(pMissile);
            int bValidSkill = 0;
            if (nSkill >= 0 && nSkill < DATATBLS_GetSkillsTxtCount(pGame->nVersion) && sub_0000000140067390(pGame->nVersion, nSkill))
                bValidSkill = 1;
            SUNIT_TeleportUnit(pGame, pOwner, nullptr, tCoord.nX, tCoord.nY, 0, bValidSkill);
        }
    }
    return sub_000000014039FEB0(pGame, pMissile, pTarget);
}
