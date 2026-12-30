struct DynamicPath_14028FE80
{
    unsigned short nXOffset;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nY;                      // 0x06
};
struct StaticPath_14028FE80
{
    char unk0x00[0x10];                     // 0x00
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct D2UnitStrc
{
    int nType;                              // 0x00
    char unk0x04[0x34];                     // 0x04
    union
    {
        DynamicPath_14028FE80* pDynamicPath;    // 0x38
        StaticPath_14028FE80* pStaticPath;      // 0x38
    };
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
bool sub_000000014028FD90(D2UnitStrc* unit, int id, int x, int y);   // 0x000000014028FD90
struct Array_1400850D0;
void sub_000000014024EEE0(int nX0, int nY0, int nX1, int nY1, int nSteps, Array_1400850D0* pOut);   // 0x000000014024EEE0

struct Point_14024EEE0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
// Points with room for 32 of them inside.
struct Points_14028FE80
{
    Point_14024EEE0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the points are in the buffer below
    Point_14024EEE0 aBuffer[32];            // 0x18

    Points_14028FE80()
    {
        pData = aBuffer;
        nCount = 0;
        nCapacity = 0x8000000000000020ULL;
    }
    ~Points_14028FE80()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            Point_14024EEE0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    Point_14024EEE0& operator[](unsigned long long n) { return pData[n]; }
};
// A line of missiles beside a unit.
struct Line_14028FE80
{
    int n00;                                // 0x00
    int nSteps;                             // 0x04
    int n08;                                // 0x08
    int nLeft;                              // 0x0C
    int nRight;                             // 0x10
};

inline int GetUnitX(const D2UnitStrc* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->nX;
    return 0;
}
inline int GetUnitY(const D2UnitStrc* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    return pUnit->pDynamicPath ? pUnit->pDynamicPath->nY : 0;
}

// Counts how many places to either side of a unit, across the way to its target, are free; false when its own is not.
// 0x000000014028FE80
bool sub_000000014028FE80(D2UnitStrc* pUnit, int nId, Line_14028FE80* pLine)
{
    const int nX = GetUnitX(pUnit);
    const int nY = GetUnitY(pUnit);
    const int nTargetX = sub_0000000140236BE0(pUnit);
    const int nTargetY = sub_0000000140236C40(pUnit);
    const int nSteps = pLine->nSteps;
    const unsigned int nPoints = nSteps * 2 + 1;
    if (!sub_000000014028FD90(pUnit, nId, nX, nY))
        return false;
    Points_14028FE80 tPoints;
    sub_000000014024EEE0(nX, nY, nTargetX, nTargetY, nSteps, reinterpret_cast<Array_1400850D0*>(&tPoints));
    pLine->nRight = 0;
    for (unsigned int i = 1; i < nPoints; i += 2)
    {
        const Point_14024EEE0& t = tPoints[i];
        if (!sub_000000014028FD90(pUnit, nId, nX + t.nX, nY + t.nY))
            break;
        ++pLine->nRight;
    }
    pLine->nLeft = 0;
    for (unsigned int i = 2; i < nPoints; i += 2)
    {
        const Point_14024EEE0& t = tPoints[i];
        if (!sub_000000014028FD90(pUnit, nId, nX + t.nX, nY + t.nY))
            break;
        ++pLine->nLeft;
    }
    return true;
}
