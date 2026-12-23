#include "D2Assert.h"
#include <cstring>

struct D2ActiveRoomStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2MissileDataStrc
{
    char _unk0x00[0x30];
    int nData;                              // 0x30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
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
    char _unk0x48[0x20];                    // 0x48
    int castId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_00000001402DFB00(D2ActiveRoomStrc* pRoom, int nType, int nClassId);   // 0x00000001402DFB00
void sub_000000014014D100(int nSoundId, int nDelayA, int nDelayC, unsigned int nIndex, int nArgE, int nDelayF, int nArgG);   // 0x000000014014D100
void sub_000000014010F530(int nSound, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
D2UnitStrc* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return -1;
    }
    return pUnit->dwUnitId;
}

inline int* MISSILE_GetDataField(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        if (D2MissileDataStrc* pData = pMissile->pMissileData)
        {
            return &pData->nData;
        }
    }
    return nullptr;
}

inline void MISSILE_SetDataField(D2UnitStrc* pMissile, int nValue)
{
    if (int* pField = MISSILE_GetDataField(pMissile))
    {
        *pField = nValue;
    }
}

// Starts the client's effects at object 0x178 of the player's room: two sounds and missile 0x175 on it.
// After Iblis-Codex's VIEW_EventObject178Request.
// 0x000000014010B770
void VIEW_EventObject178Request()
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
    {
        return;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
    {
        return;
    }
    D2UnitStrc* pObject = sub_00000001402DFB00(pRoom, 2, 0x178);
    if (!pObject)
    {
        return;
    }

    sub_000000014014D100(0x1251, 0, 0x15E, 0, 0, 0, 0);
    sub_000000014010F530(0x23, pObject, nullptr, nullptr, false);
    const int nX = UNITS_GetXPosition(pObject);
    const int nY = UNITS_GetYPosition(pObject);
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 1;
    tMissile.pOwner = pPlayer;
    tMissile.nX = nX;
    tMissile.nY = nY;
    tMissile.nSkill = 0;
    tMissile.nSkillLevel = 1;
    tMissile.castId = -1;
    tMissile.nMissile = 0x175;
    *reinterpret_cast<int*>(&tMissile._unk0x78[0]) = 0;
    D2UnitStrc* pMissile = sub_00000001401316E0(&tMissile, 0);
    if (pMissile)
    {
        MISSILE_SetDataField(pMissile, UNITS_GetUnitId(pObject));
    }
}
