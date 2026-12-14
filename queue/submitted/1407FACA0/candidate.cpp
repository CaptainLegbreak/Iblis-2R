struct Int2_1407FACA0
{
    int x;
    int y;
};
struct Mask2_1407FACA0
{
    int aLane[2];

    Mask2_1407FACA0(int nX, int nY)
    {
        aLane[0] = nX;
        aLane[1] = nY;
    }
};
struct Bounds_1407FACA0
{
    unsigned char nFlags;                   // 0x00, 1: has a minimum, 2: has a maximum
    char unk0x01[0x67];
    Int2_1407FACA0 tMin;                    // 0x68
    Int2_1407FACA0 tMax;                    // 0x70
};

inline Mask2_1407FACA0 LessThan_1407FACA0(const Int2_1407FACA0& tA, const Int2_1407FACA0& tB)
{
    return Mask2_1407FACA0(tA.x < tB.x ? -1 : 0, tA.y < tB.y ? -1 : 0);
}

inline Mask2_1407FACA0 GreaterThan_1407FACA0(const Int2_1407FACA0& tA, const Int2_1407FACA0& tB)
{
    return Mask2_1407FACA0(tA.x > tB.x ? -1 : 0, tA.y > tB.y ? -1 : 0);
}

inline bool Any_1407FACA0(const Mask2_1407FACA0& tMask)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (tMask.aLane[i] != 0)
            return true;
    }
    return false;
}

// Whether the point lies inside the bounds: not below the minimum when one is set, not above the maximum when one
// is set.
// 0x00000001407FACA0
bool sub_00000001407FACA0(const Int2_1407FACA0* pPoint, const Bounds_1407FACA0* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Mask2_1407FACA0 tBelow = LessThan_1407FACA0(*pPoint, pBounds->tMin);
        if (Any_1407FACA0(tBelow))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Mask2_1407FACA0 tAbove = GreaterThan_1407FACA0(*pPoint, pBounds->tMax);
        if (Any_1407FACA0(tAbove))
            return false;
    }
    return true;
}
