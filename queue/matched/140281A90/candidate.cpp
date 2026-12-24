struct StaticPath_140281A90
{
    unsigned char pad00[0x10];
    int nX;                                     // 0x10
    int nY;                                     // 0x14
};

struct DynamicPath_140281A90
{
    unsigned short wOffsetX;                    // 0x00
    unsigned short wPosX;                       // 0x02
    unsigned short wOffsetY;                    // 0x04
    unsigned short wPosY;                       // 0x06
};

struct Unit_140281A90
{
    int nUnitType;                              // 0x00
    unsigned char pad04[0x34];
    union
    {
        StaticPath_140281A90* pStaticPath;      // 0x38
        DynamicPath_140281A90* pDynamicPath;    // 0x38
    };
};

inline int GetX_140281A90(Unit_140281A90* pUnit)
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

inline int GetY_140281A90(Unit_140281A90* pUnit)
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

inline int Abs_140281A90(int nValue)
{
    return nValue < 0 ? -nValue : nValue;
}

// 0x0000000140281A90
int sub_0000000140281A90(Unit_140281A90* pUnit, int nX, int nY)
{
    int nAbsX = Abs_140281A90(nX - GetX_140281A90(pUnit));
    int nAbsY = Abs_140281A90(nY - GetY_140281A90(pUnit));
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
