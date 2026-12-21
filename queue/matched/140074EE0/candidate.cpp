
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

struct Viewport_140074EE0
{
    char aUnknown000[0x14C];
    int nLeft;                  // 0x14C
    int nTop;                   // 0x150
    int nWidth;                 // 0x154
    int nHeight;                // 0x158
};

// True when the screen point lies inside the rectangle placed at the unit's isometric screen position.
// 0x0000000140074EE0
int sub_0000000140074EE0(D2UnitStrc* pUnit, Viewport_140074EE0* pView, int nX, int nY)
{
    int nUnitX = UNITS_GetXPosition(pUnit);
    int nUnitY = UNITS_GetYPosition(pUnit);
    int nLeft = (nUnitX - nUnitY) * 16 + pView->nLeft;
    if (nX < nLeft)
        return 0;
    int nTop = pView->nTop + (nUnitY + nUnitX) * 8;
    if (nY < nTop)
        return 0;
    if (nX > pView->nWidth + nLeft)
        return 0;
    if (nY > pView->nHeight + nTop)
        return 0;
    return 1;
}
