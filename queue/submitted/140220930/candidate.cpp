struct PathPoint_140220930
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct DynamicPath_140220930
{
    PathPoint_140220930 tGameCoords;            // 0x00
};

struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    union
    {
        DynamicPath_140220930* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

inline int UNITS_GetXPosition_140220930(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->tGameCoords.wPosX;
        else
            return 0;
    }
}

inline int UNITS_GetYPosition_140220930(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->tGameCoords.wPosY : 0;
    }
}

struct Owner_140220930
{
    D2CoordStrc sub_0000000140220930(D2UnitStrc* pUnit);
};

// Returns the unit's coordinates (static path for objects, items and tiles; the dynamic path otherwise). `this` is unused.
// 0x0000000140220930
D2CoordStrc Owner_140220930::sub_0000000140220930(D2UnitStrc* pUnit)
{
    D2CoordStrc tCoords;
    tCoords.nX = UNITS_GetXPosition_140220930(pUnit);
    tCoords.nY = UNITS_GetYPosition_140220930(pUnit);
    return tCoords;
}
