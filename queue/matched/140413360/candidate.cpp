typedef unsigned short uint16_t;

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int dwPosX;                             // 0x10
    int dwPosY;                             // 0x14
};

struct D2DynamicPathStrc
{
    uint16_t wOffsetX;                      // 0x00
    uint16_t wPosX;                         // 0x02
    uint16_t wOffsetY;                      // 0x04
    uint16_t wPosY;                         // 0x06
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;    // 0x38
    };
};


inline int GetUnitX_140413360(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}

inline int GetUnitY_140413360(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}

// 0x0000000140413360
int sub_0000000140413360(D2UnitStrc* pUnit, int nX, int nY)
{
    int nUnitX = GetUnitX_140413360(pUnit);
    int nDistX = nUnitX - nX;
    int nUnitY = GetUnitY_140413360(pUnit);
    int nDistY = nUnitY - nY;
    if (nDistX < 0)
        nDistX = nX - nUnitX;
    if (nDistY < 0)
        nDistY = nY - nUnitY;
    if (nDistX > nDistY)
        return (nDistY + 2 * nDistX) / 2;
    return (nDistX + 2 * nDistY) / 2;
}
