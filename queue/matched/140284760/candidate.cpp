struct StaticPath_140284760
{
    char pad00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct DynamicPath_140284760
{
    unsigned short nFractionX;              // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFractionY;              // 0x04
    unsigned short nY;                      // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x30];
    union
    {
        DynamicPath_140284760* pDynamicPath;    // 0x038
        StaticPath_140284760* pStaticPath;      // 0x038
    };
    char pad040[0x138];
    int cachedType;                      // 0x178, the type and class the two sizes below belong to
    int cachedKind;                       // 0x17C
    unsigned int width;                    // 0x180
    unsigned int height;                    // 0x184
};
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600

inline int GetClientCoordX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}
inline int GetClientCoordY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}
inline unsigned int GetUnitSizeX(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
    return pUnit->width;
}

// Whether the unit stands next to a rectangle given by its middle and size, counting the corners only for a large unit;
// a rectangle without a size is a point.
// 0x0000000140284760
int sub_0000000140284760(D2UnitStrc* pUnit, int nX, int nY, int nSizeX, int nSizeY)
{
    const int nUnitX = GetClientCoordX(pUnit);
    const int nUnitY = GetClientCoordY(pUnit);
    const int nLeft = nX - nSizeX / 2;
    const int nTop = nY - nSizeY / 2;
    if (nSizeX >= 1 && nSizeY >= 1)
    {
        if (nUnitX < nLeft - 2 || nUnitX > nLeft + nSizeX + 2 || nUnitY < nTop - 2 || nUnitY > nTop + nSizeY + 2)
            return 0;
        const int nRight = nLeft + nSizeX;
        const int nBottom = nTop + nSizeY;
        if (GetUnitSizeX(pUnit) > 2)
            return 1;
        if (nUnitY < nTop - 1)
        {
            if (nUnitX < nLeft - 1 || nUnitX > nRight + 1)
                return 0;
        }
        else if (nUnitY > nBottom + 1)
        {
            if (nUnitX < nLeft - 1 || nUnitX > nRight + 1)
                return 0;
        }
        return 1;
    }
    return nUnitX >= nLeft - 1 && nUnitX <= nLeft + 1 && nUnitY >= nTop - 1 && nUnitY <= nTop + 1;

}
