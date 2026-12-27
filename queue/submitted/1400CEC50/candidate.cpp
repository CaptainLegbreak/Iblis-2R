#include "D2Assert.h"
#include <cstring>

struct D2StatListStrc;
struct StatRecord_1400DD5D0;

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

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x88 - 0x40];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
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

struct Settings_077F30
{
    char _unk0x00[0x68];
    int nSkillUseCounter;                   // 0x68
};

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
StatRecord_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
// iblis: differs the same object, seen through the types this unit names
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object, seen through the types this unit names
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

__forceinline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// non-original: the pointer in a class of its own decides where it is loaded
inline unsigned int CLIENT_GetNextCastId()
{
    struct
    {
        Settings_077F30* p;
    } tGame;
    tGame.p = g_0000000141D22448;
    if (!tGame.p)
    {
        return 0xFFFFFFFF;
    }
    const int nCastId = tGame.p->nSkillUseCounter == 0x7FFFFFFE ? 1 : tGame.p->nSkillUseCounter + 1;
    tGame.p->nSkillUseCounter = nCastId;
    return nCastId;
}

// Throws a square of missiles around a unit, stronger with the owner's level.
// 0x00000001400CEC50
void sub_00000001400CEC50(D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    const int nCastId = CLIENT_GetNextCastId();
    for (int x = 1; x < 5; ++x)
    {
        for (int y = 1; y < 5; ++y)
        {
            D2MissileStrc tMissile;
            memset(&tMissile, 0, sizeof(tMissile));
            tMissile.dwFlags = 3;
            tMissile.nX = UNITS_GetXPosition(pUnit);
            tMissile.nY = UNITS_GetYPosition(pUnit);
            if (x & 1)
                tMissile.nTargetX = x * 5;
            else
                tMissile.nTargetX = -x * 5;
            if (y & 1)
                tMissile.nTargetY = y * 5;
            else
                tMissile.nTargetY = -y * 5;
            tMissile.pOwner = pOwner;
            tMissile.nMissile = 62;
            int nLevel = STATLIST_UnitGetStatValue(pOwner, 12, 0) / 5;
            if (nLevel < 1)
                nLevel = 1;
            if (nLevel > 8)
                nLevel = 8;
            tMissile.nSkillLevel = nLevel;
            tMissile.castId = nCastId;
            MISSILE_CreateClientMissile(&tMissile, 0);
        }
    }
}
