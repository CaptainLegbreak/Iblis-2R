// Tests a point against a box's optional lower (flag 1) and upper (flag 2) bounds, component by component as
// unsigned values, through all-ones masks; true when no component is out of range.
struct UInt4_140789FE0
{
    unsigned int a[4];
};

struct Mask4_140789FE0
{
    unsigned int a[4];

    __forceinline Mask4_140789FE0(const UInt4_140789FE0& l, const UInt4_140789FE0& r)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = l.a[i] < r.a[i] ? 0xFFFFFFFFu : 0u;
    }

    bool Any() const
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (a[i] != 0)
                return true;
        }
        return false;
    }
};

struct Bounds_140789FE0
{
    unsigned int nFlags;                        // 0x00
    char aUnk04[0x68 - 0x04];
    UInt4_140789FE0 vMin;                       // 0x68
    UInt4_140789FE0 vMax;                       // 0x78
};

// 0x0000000140789FE0
bool sub_0000000140789FE0(const UInt4_140789FE0* pPoint, const Bounds_140789FE0* pBounds)
{
    unsigned int nFlags = pBounds->nFlags;
    if ((nFlags & 1) && Mask4_140789FE0(*pPoint, pBounds->vMin).Any())
        return false;
    if ((nFlags & 2) && Mask4_140789FE0(pBounds->vMax, *pPoint).Any())
        return false;
    return true;
}
