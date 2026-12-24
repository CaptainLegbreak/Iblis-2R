struct Int2_140789B80
{
    int x;
    int y;
};
struct Mask2_140789B80
{
    int aLane[2];

    Mask2_140789B80(int nX, int nY)
    {
        aLane[0] = nX;
        aLane[1] = nY;
    }
};
struct Bounds_140789B80
{
    unsigned char nFlags;                   // 0x00, 1: has a minimum, 2: has a maximum
    char unk0x01[0x67];
    Int2_140789B80 tMin;                    // 0x68
    Int2_140789B80 tMax;                    // 0x70
};

inline Mask2_140789B80 LessThan_140789B80(const Int2_140789B80& tA, const Int2_140789B80& tB)
{
    return Mask2_140789B80(tA.x < tB.x ? -1 : 0, tA.y < tB.y ? -1 : 0);
}

inline Mask2_140789B80 GreaterThan_140789B80(const Int2_140789B80& tA, const Int2_140789B80& tB)
{
    return Mask2_140789B80(tA.x > tB.x ? -1 : 0, tA.y > tB.y ? -1 : 0);
}

inline bool Any_140789B80(const Mask2_140789B80& tMask)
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
// 0x0000000140789B80
bool sub_0000000140789B80(const Int2_140789B80* pPoint, const Bounds_140789B80* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Mask2_140789B80 tBelow = LessThan_140789B80(*pPoint, pBounds->tMin);
        if (Any_140789B80(tBelow))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Mask2_140789B80 tAbove = GreaterThan_140789B80(*pPoint, pBounds->tMax);
        if (Any_140789B80(tAbove))
            return false;
    }
    return true;
}
