#include "D2Assert.h"

// Client missile: picks the nearest target in range for a homing missile (D2Client/UNIT), and hands it to 0x1401238F0.
// Returns 1 when the missile keeps its course.

extern "C" float ceilf(float); // 0x1415A72F8

struct D2LevelStrc
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};

struct D2UnitStrc;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x70 - 0x08];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char _unk0x08[0x10 - 0x08];
    int dwPosX;                              // 0x10
    int dwPosY;                              // 0x14
};

struct D2MissileDataStrc
{
    char _unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x14 - 0x12];
    float flCurrentFrame;                    // 0x14
    char _unk0x18[0x30 - 0x18];
    int dwFlags;                            // 0x30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x0C - 0x08];
    int mode;                         // 0x0C
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0x60];
    int nOuterVelocity;                           // 0x60
};

struct Search_1401D53E0
{
    void* pFound;                           // 0x00
    int nIndex;                             // 0x08
    void* pFallback;                        // 0x10
    int nKeyA;                              // 0x18
    int nKeyB;                              // 0x1C
    int nCount;                             // 0x20
};

struct Unit;
struct Unit_14006EC60;
struct Object_00000001401B8EC0;
struct Item_00000001401B8EC0;

Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_00000001401B8EC0(Object_00000001401B8EC0* pObject, Item_00000001401B8EC0* pItem);   // 0x00000001401B8EC0
void sub_00000001401B82C0(void* pRoot, int nA, int nB, int nMode, int nTag, int (*pfnVisit)(void*, Search_1401D53E0*), Search_1401D53E0* pSearch, int nFlags);   // 0x00000001401B82C0
void sub_00000001401238F0(D2UnitStrc* pMissile, void* pTarget);   // 0x00000001401238F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

inline D2UnitStrc* GetOwner(D2UnitStrc* pUnit)
{
    return (D2UnitStrc*)sub_000000014006EC60((Unit_14006EC60*)pUnit);
}

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        return !pUnit->mode || pUnit->mode == 17;
    case 1:
        return !pUnit->mode || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}

inline int* MISSILE_GetFlagsPtr(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
    {
        return &pUnit->pMissileData->dwFlags;
    }
    return nullptr;
}

inline int MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    int* pFlags = MISSILE_GetFlagsPtr(pUnit);
    if (pFlags)
    {
        return *pFlags;
    }
    return 0;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
    {
        return (int)ceilf(pUnit->pMissileData->flCurrentFrame / 40.0f);
    }
    return 0;
}

inline D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pPath)
{
    if (!pPath)
    {
        return nullptr;
    }
    return pPath->pTargetUnit;
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->dwPosX;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosX;
        }
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosY;
        }
        return 0;
    }
}

// 0x0000000140123C00
int sub_0000000140123C00(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    D2_ASSERT(pMissile);
    D2_ASSERT(pMissile->dwUnitType != 5);

    D2DynamicPathStrc* pPath = pMissile->pDynamicPath;
    D2UnitStrc* pOwner = GetOwner(pMissile);
    if (!pOwner || (pOwner->dwFlagEx & 0x10000) || UNITS_IsDead(pOwner))
    {
        return 1;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    if (pRoom && DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId))
    {
        return 1;
    }

    const int nFlags = MISSILE_GetFlags(pMissile);
    if (!pTarget && (nFlags & 4))
    {
        return 1;
    }

    if (nFlags & 1)
    {
        if (!pTarget)
        {
            return 1;
        }
        if (pPath)
        {
            if (pTarget != pPath->pTargetUnit)
            {
                return 0;
            }
            return 1;
        }
    }
    else
    {
        if (!(nFlags & 2))
        {
            return 1;
        }

        if (MISSILE_GetCurrentFrame(pMissile) > 0)
        {
            if (nFlags & 4)
            {
                return 1;
            }
            return 0;
        }

        Record_1400DD730* pRecord = sub_00000001400DD730(pMissile->nDataSet, pMissile->dwClassId);
        if (!pRecord)
        {
            return 1;
        }

        const int nRange = pRecord->nOuterVelocity;
        if (MISSILE_GetFlags(pMissile) & 4)
        {
            return 1;
        }

        D2UnitStrc* pSource = GetOwner(pMissile);
        if (!pSource)
        {
            return 1;
        }

        const int nY = UNITS_GetY(pMissile);
        const int nX = UNITS_GetX(pMissile);
        Search_1401D53E0 tSearch;
        tSearch.pFound = nullptr;
        tSearch.nIndex = -1;
        tSearch.pFallback = nullptr;
        tSearch.nKeyA = -1;
        tSearch.nKeyB = -1;
        tSearch.nCount = 0;
        sub_00000001401B82C0(pSource, nX, nY, nRange,
     0xA283, (int (*)(void*, Search_1401D53E0*))sub_00000001401B8EC0, &tSearch, 0);
        tSearch.pFound = !tSearch.pFound ? tSearch.pFallback : tSearch.pFound;
        sub_00000001401238F0(pMissile, tSearch.pFound);
    }
    return 0;
}
