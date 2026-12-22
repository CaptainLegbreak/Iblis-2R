struct D2GameStrc;
struct D2StaticPathStrc
{
    char pad00[0x10];
    int nXPos;                                    // 0x10
    int nYPos;                                    // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                    // 0x00
    unsigned short wPosX;                       // 0x02
    unsigned short wOffsetY;                    // 0x04
    unsigned short wPosY;                       // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                             // 0x00
    char pad04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;        // 0x38
        D2StaticPathStrc* pStaticPath;          // 0x38
    };
};
int sub_000000014046AA40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nParam3, int nParam4, void* pParam5, int nX, int nY, int* p8, int* p9, int* pOutX, int* pOutY, int n12);   // 0x000000014046AA40
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void sub_00000001403BA9F0(D2UnitStrc* pUnit, int nParam1, int nParam2, unsigned short nParam3, unsigned short nParam4, int nParam5);   // 0x00000001403BA9F0
// iblis: differs the last argument is stored as an int here

inline int UNITS_GetXPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetYPosition(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// Looks for a spot around the unit and, when there is one, passes it on (or the unit's own when none was given).
// 0x0000000140472120
int sub_0000000140472120(D2GameStrc* pGame, D2UnitStrc* pUnit, int nParam3, int nParam4)
{
    int n8 = 6;
    int n9 = -1;
    int nOutX = 0;
    int nOutY = 0;
    int nX = UNITS_GetXPosition(pUnit);
    int nY = UNITS_GetYPosition(pUnit);
    if (!sub_000000014046AA40(pGame, pUnit, nParam3, nParam4, nullptr, nX, nY, &n8, &n9, &nOutX, &nOutY, 0))
        return 0;
    if (!nOutX)
        nOutX = nX;
    else
        nY = nOutY;
    sub_00000001403BA9F0(pUnit, nParam3, nParam4, nOutX, nY, 0);
    return 1;
}
