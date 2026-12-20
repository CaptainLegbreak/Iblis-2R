#include "D2Assert.h"

struct D2DynamicPathStrc { unsigned short wOffsetX,wPosX,wOffsetY,wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct RoomData;
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned int sub_000000014027F4D0(D2UnitStrc* pUnit);   // 0x000000014027F4D0
void sub_00000001402EB6A0(RoomData* pData, int nX, int nY, unsigned int nValue);   // 0x00000001402EB6A0

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

// Passes the unit's position and 0x14027F4D0's value to its room's data.
// 0x00000001400EE9B0
void sub_00000001400EE9B0(D2UnitStrc* pUnit)
{
    int nX = UNITS_GetXPosition(pUnit);
    int nY = UNITS_GetYPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    unsigned int nValue = sub_000000014027F4D0(pUnit);
    D2_ASSERT(pRoom);
    sub_00000001402EB6A0(pRoom->data, nX, nY, nValue);
}
