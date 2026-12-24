// Returns whether an 4-component integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int4_140789D40
{
    int a[4];
};

struct Bounds_140789D40
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int4_140789D40 tMin;                    // 0x68
    Int4_140789D40 tMax;                    // 0x78
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int4_140789D40 AtLeast_140789D40(const Int4_140789D40& p, const Int4_140789D40& q)
{
    Int4_140789D40 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    r.a[3] = (p.a[3] >= q.a[3]) - 1;
    return r;
}

inline Int4_140789D40 AtMost_140789D40(const Int4_140789D40& p, const Int4_140789D40& q)
{
    Int4_140789D40 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    r.a[3] = (p.a[3] <= q.a[3]) - 1;
    return r;
}

inline bool AllZero_140789D40(const Int4_140789D40& r)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x0000000140789D40
bool sub_0000000140789D40(const Int4_140789D40* pPoint, const Bounds_140789D40* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int4_140789D40 r = AtLeast_140789D40(*pPoint, pBounds->tMin);
        if (!AllZero_140789D40(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int4_140789D40 r = AtMost_140789D40(*pPoint, pBounds->tMax);
        if (!AllZero_140789D40(r))
            return false;
    }
    return true;
}
