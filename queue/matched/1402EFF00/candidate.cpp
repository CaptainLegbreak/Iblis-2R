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

struct Unit_1402EFE90;
void sub_00000001402EFE90(Unit_1402EFE90* pUnit, short n2, short n3);   // 0x00000001402EFE90

inline int GetUnitX_1402EFF00(D2UnitStrc* pUnit)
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

inline int GetUnitY_1402EFF00(D2UnitStrc* pUnit)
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

// Calls 0x1402EFE90 with the unit's own position (static path for objects, items and tiles, the dynamic path otherwise).
// 0x00000001402EFF00
void sub_00000001402EFF00(D2UnitStrc* pUnit)
{
    sub_00000001402EFE90((Unit_1402EFE90*)pUnit, GetUnitX_1402EFF00(pUnit), GetUnitY_1402EFF00(pUnit));
}
