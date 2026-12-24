struct Vec2_14078A0D0 {
    float x;   // 0x00
    float y;   // 0x04
};

struct Mask2_14078A0D0 {
    int n[2];
    Mask2_14078A0D0(int a, int b) { n[0] = a; n[1] = b; }
};

struct Limits_14078A0D0 {
    unsigned int nFlags;            // 0x00 (1: check the minimum, 2: check the maximum)
    unsigned char pad04[0x64];
    Vec2_14078A0D0 vMin;            // 0x68
    Vec2_14078A0D0 vMax;            // 0x70
};

// Per component: 0 where a is at least b, -1 elsewhere.
inline Mask2_14078A0D0 Less_14078A0D0(const Vec2_14078A0D0& a, const Vec2_14078A0D0& b)
{
    return Mask2_14078A0D0((a.x >= b.x) - 1, (a.y >= b.y) - 1);
}

inline bool None_14078A0D0(const Mask2_14078A0D0& tMask)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (tMask.n[i] != 0)
            return false;
    }
    return true;
}

// Whether the point lies within the enabled limits (flag 1: not below the minimum, flag 2: not above the maximum).
// 0x000000014078A0D0
bool sub_000000014078A0D0(const Vec2_14078A0D0* pPoint, const Limits_14078A0D0* pLimits)
{
    if ((pLimits->nFlags & 1) && !None_14078A0D0(Less_14078A0D0(*pPoint, pLimits->vMin)))
        return false;
    if ((pLimits->nFlags & 2) && !None_14078A0D0(Less_14078A0D0(pLimits->vMax, *pPoint)))
        return false;
    return true;
}
