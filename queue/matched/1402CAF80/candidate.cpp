struct StaticPath_1402CAF80
{
    unsigned char pad00[0x10];
    int nX;                                     // 0x10
    int nY;                                     // 0x14
};

struct DynamicPath_1402CAF80
{
    unsigned short wOffsetX;                    // 0x00
    unsigned short wPosX;                       // 0x02
    unsigned short wOffsetY;                    // 0x04
    unsigned short wPosY;                       // 0x06
};

struct Unit_1402CAF80
{
    int nUnitType;                              // 0x00
    unsigned char pad04[0x34];
    union
    {
        StaticPath_1402CAF80* pStaticPath;      // 0x38
        DynamicPath_1402CAF80* pDynamicPath;    // 0x38
    };
};

inline int GetX_1402CAF80(Unit_1402CAF80* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosX;
    return 0;
}

inline int GetY_1402CAF80(Unit_1402CAF80* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wPosY;
    return 0;
}

inline int Abs_1402CAF80(int nValue)
{
    return nValue < 0 ? -nValue : nValue;
}

// 0x00000001402CAF80
int sub_00000001402CAF80(Unit_1402CAF80* pUnit, int nX, int nY)
{
    int nAbsX = Abs_1402CAF80(nX - GetX_1402CAF80(pUnit));
    int nAbsY = Abs_1402CAF80(nY - GetY_1402CAF80(pUnit));
    int nDistanceX = nAbsX;
    if (nDistanceX < 0)
        nDistanceX = 0;
    int nDistanceY = nAbsY;
    if (nDistanceY < 0)
        nDistanceY = 0;
    int nSum = nDistanceY + 2 * nDistanceX;
    if (nDistanceX <= nDistanceY)
        nSum = nDistanceX + 2 * nDistanceY;
    return nSum / 2;
}
