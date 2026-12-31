extern "C" void* memset(void*, int, unsigned long long);

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char pad00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct PathPoint_1402268A0
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct PathSpan_1402268A0
{
    PathPoint_1402268A0* pData;             // 0x00
    unsigned long long nSize;               // 0x08

    template <int N> __forceinline PathSpan_1402268A0(PathPoint_1402268A0 (&a)[N]) : pData(a), nSize(N) {}
    __forceinline PathPoint_1402268A0& operator[](unsigned long long n) const { return pData[n]; }
};
struct PathFilter_1402268A0
{
    int nSize;                              // 0x00
    int nBlockMask;                         // 0x04
    int nStopMask;                          // 0x08
};
struct IUnitCallback_1402268A0
{
    virtual void Slot0();
    virtual bool Invoke(D2UnitStrc*&& pUnit);
};
// A callable kept in place, or on the heap when the pointer's low bit is set.
struct UnitFunction_1402268A0
{
    union
    {
        unsigned long long nObject;         // 0x00
        unsigned char nTag;                 // 0x00
    };

    __forceinline IUnitCallback_1402268A0* Get()
    {
        if (nTag & 1)
            return reinterpret_cast<IUnitCallback_1402268A0*>(nObject & ~1ull);
        return reinterpret_cast<IUnitCallback_1402268A0*>(this);
    }
    __forceinline explicit operator bool() { return Get() != nullptr; }
    __forceinline bool operator()(D2UnitStrc* pUnit) { return Get()->Invoke(static_cast<D2UnitStrc*&&>(pUnit)); }
};
typedef int (*D2UnitFindCallback)(D2UnitStrc* pUnit, void* pArg);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_0000000140224A70(D2UnitStrc* pUnit, int nSize);   // 0x0000000140224A70
__declspec(noalias) bool sub_0000000140226380(D2ActiveRoomStrc* pRoom, PathPoint_1402268A0 tFrom, PathPoint_1402268A0 tTo, int nPattern, int nBlockMask, int nStopMask, PathSpan_1402268A0* pPath, unsigned int* pnPoints);   // 0x0000000140226380
unsigned short sub_0000000140264600(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask);   // 0x0000000140264600
D2UnitStrc* sub_0000000140281B40(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitFindCallback pfCallback, void* pArg, int nSize, int nFlags);   // 0x0000000140281B40
int sub_0000000140181BA0(D2UnitStrc* pUnit, void* pArg);   // 0x0000000140181BA0
// iblis: differs a callback that reads none of its arguments, passed here as a unit filter

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

// __declspec(noalias) on sub_0000000140226380 stands for what the link knew of it; it is not original.
// Follows the straight path from a unit to a point and hands every unit met on the way to the callback, until it says stop.
// Returns whether the path reached the point.
// 0x00000001402268A0
bool sub_00000001402268A0(unsigned char nVersion, D2UnitStrc* pUnit, int nX, int nY, const PathFilter_1402268A0* pFilter, UnitFunction_1402268A0& fnCallback)
{
    if (!fnCallback)
        return false;
    if (!pUnit)
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return false;
    const int nMask = pFilter->nBlockMask | pFilter->nStopMask;
    const int nPattern = sub_0000000140224A70(pUnit, pFilter->nSize);
    PathPoint_1402268A0 tFrom;
    tFrom.nX = UNITS_GetXPosition(pUnit);
    tFrom.nY = UNITS_GetYPosition(pUnit);
    PathPoint_1402268A0 tTo;
    tTo.nX = nX;
    tTo.nY = nY;
    PathPoint_1402268A0 aPoints[78] = {};
    PathSpan_1402268A0 tPath(aPoints);
    unsigned int nPoints = 0;
    const bool bReached = sub_0000000140226380(pRoom, tFrom, tTo, nPattern, pFilter->nBlockMask, pFilter->nStopMask, &tPath, &nPoints);
    for (unsigned int i = 0; i < nPoints; ++i)
    {
        const int nPointX = tPath[i].nX;
        const int nPointY = tPath[i].nY;
        const unsigned short nFound = sub_0000000140264600(pRoom, nPointX, nPointY, pFilter->nSize, nMask);
        if (!nFound)
            continue;
        D2UnitStrc* pFound = sub_0000000140281B40(nVersion, pRoom, nPointX, nPointY, sub_0000000140181BA0, nullptr, pFilter->nSize, nMask);
        if (!pFound)
            continue;
        if (!fnCallback(pFound))
            break;
    }
    return bReached;
}
