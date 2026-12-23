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

struct Unit_14033AAC0;
void sub_000000014033AAC0(Unit_14033AAC0* pUnit, short n2, short n3);   // 0x000000014033AAC0

inline int GetUnitX_14033AB30(D2UnitStrc* pUnit)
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

inline int GetUnitY_14033AB30(D2UnitStrc* pUnit)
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

// Calls 0x14033AAC0 with the unit's own position (static path for objects, items and tiles, the dynamic path otherwise).
// 0x000000014033AB30
void sub_000000014033AB30(D2UnitStrc* pUnit)
{
    sub_000000014033AAC0((Unit_14033AAC0*)pUnit, GetUnitX_14033AB30(pUnit), GetUnitY_14033AB30(pUnit));
}
