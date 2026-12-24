// Returns whether an integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int3_140789C50
{
    int a[3];
};

struct Bounds_140789C50
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int3_140789C50 tMin;                    // 0x68
    Int3_140789C50 tMax;                    // 0x74
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int3_140789C50 AtLeast_140789C50(const Int3_140789C50& p, const Int3_140789C50& q)
{
    Int3_140789C50 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    return r;
}

inline Int3_140789C50 AtMost_140789C50(const Int3_140789C50& p, const Int3_140789C50& q)
{
    Int3_140789C50 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    return r;
}

inline bool AllZero_140789C50(const Int3_140789C50& r)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x0000000140789C50
bool sub_0000000140789C50(const Int3_140789C50* pPoint, const Bounds_140789C50* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int3_140789C50 r = AtLeast_140789C50(*pPoint, pBounds->tMin);
        if (!AllZero_140789C50(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int3_140789C50 r = AtMost_140789C50(*pPoint, pBounds->tMax);
        if (!AllZero_140789C50(r))
            return false;
    }
    return true;
}
