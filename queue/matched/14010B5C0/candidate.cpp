#include "D2Assert.h"
#include <cstring>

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
    D2DrlgRoomStrc* data;              // 0x18
};

struct Registry_14028B4C0
{
    char aPad[0x488];
    char tField;                            // 0x488
    char aPad489[0x1F];
    char tField4A8;                         // 0x4A8
};

struct Flags_14010B5C0
{
    bool bFirst;                            // 0x00
    bool bSecond;                           // 0x01
};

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
    char _unk0x00[0x34];
    int nTargetY;                           // 0x34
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
    char _unk0x40[0x1BD - 0x40];
    unsigned char nVersion;                 // 0x1BD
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
extern int g_0000000141ED4990;   // 0x0000000141ED4990
extern int g_0000000141ED4994;   // 0x0000000141ED4994
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0
void sub_00000001400E3B70(unsigned char nVersion, int nClass, int bForce);   // 0x00000001400E3B70
D2UnitStrc* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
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

// Starts the light event of level 108: tells the listeners once, then creates missile 0x174 on the player there.
// After Iblis-Codex's VIEW_EventLevel108Request.
// 0x000000014010B5C0
void VIEW_EventLevel108Request()
{
    if (!g_0000000141ED4990)
    {
        Registry_14028B4C0* pRegistry = sub_000000014028B4C0();
        Flags_14010B5C0 tFlags;
        tFlags.bFirst = true;
        tFlags.bSecond = false;
        sub_00000001400780C0(&pRegistry->tField4A8, &tFlags);
    }
    g_0000000141ED4994 = 1;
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
    if (pRoom->data->pLevel->nLevelId != 108)
    {
        return;
    }

    const int nX = UNITS_GetXPosition(pPlayer);
    const int nY = UNITS_GetYPosition(pPlayer);
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 1;
    tMissile.pOwner = pPlayer;
    tMissile.nX = nX;
    tMissile.nY = nY;
    tMissile.nSkill = 0;
    tMissile.nSkillLevel = 1;
    tMissile.castId = -1;
    tMissile.nMissile = 0x174;
    *reinterpret_cast<int*>(&tMissile._unk0x78[0]) = 0;
    sub_00000001401316E0(&tMissile, 0);
    sub_00000001400E3B70(pPlayer->nVersion, 0xF3, 1);
}
