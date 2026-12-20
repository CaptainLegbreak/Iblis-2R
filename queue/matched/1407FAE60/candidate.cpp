// Returns whether an 4-component integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int4_1407FAE60
{
    int a[4];
};

struct Bounds_1407FAE60
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int4_1407FAE60 tMin;                    // 0x68
    Int4_1407FAE60 tMax;                    // 0x78
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int4_1407FAE60 AtLeast_1407FAE60(const Int4_1407FAE60& p, const Int4_1407FAE60& q)
{
    Int4_1407FAE60 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    r.a[3] = (p.a[3] >= q.a[3]) - 1;
    return r;
}

inline Int4_1407FAE60 AtMost_1407FAE60(const Int4_1407FAE60& p, const Int4_1407FAE60& q)
{
    Int4_1407FAE60 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    r.a[3] = (p.a[3] <= q.a[3]) - 1;
    return r;
}

inline bool AllZero_1407FAE60(const Int4_1407FAE60& r)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x00000001407FAE60
bool sub_00000001407FAE60(const Int4_1407FAE60* pPoint, const Bounds_1407FAE60* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int4_1407FAE60 r = AtLeast_1407FAE60(*pPoint, pBounds->tMin);
        if (!AllZero_1407FAE60(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int4_1407FAE60 r = AtMost_1407FAE60(*pPoint, pBounds->tMax);
        if (!AllZero_1407FAE60(r))
            return false;
    }
    return true;
}
