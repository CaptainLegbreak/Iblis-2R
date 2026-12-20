// Returns whether an integer point lies inside a box: when the box has a minimum (flag 1) every coordinate must be
// at least the minimum, and when it has a maximum (flag 2) at most the maximum.
struct Int3_1407FAD70
{
    int a[3];
};

struct Bounds_1407FAD70
{
    unsigned char nFlags;                   // 0x00
    char unk0x01[0x68 - 0x01];
    Int3_1407FAD70 tMin;                    // 0x68
    Int3_1407FAD70 tMax;                    // 0x74
};

// Component-wise result: 0 where the test holds, -1 where it fails.
inline Int3_1407FAD70 AtLeast_1407FAD70(const Int3_1407FAD70& p, const Int3_1407FAD70& q)
{
    Int3_1407FAD70 r;
    r.a[0] = (p.a[0] >= q.a[0]) - 1;
    r.a[1] = (p.a[1] >= q.a[1]) - 1;
    r.a[2] = (p.a[2] >= q.a[2]) - 1;
    return r;
}

inline Int3_1407FAD70 AtMost_1407FAD70(const Int3_1407FAD70& p, const Int3_1407FAD70& q)
{
    Int3_1407FAD70 r;
    r.a[0] = (p.a[0] <= q.a[0]) - 1;
    r.a[1] = (p.a[1] <= q.a[1]) - 1;
    r.a[2] = (p.a[2] <= q.a[2]) - 1;
    return r;
}

inline bool AllZero_1407FAD70(const Int3_1407FAD70& r)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (r.a[i] != 0)
            return false;
    }
    return true;
}

// 0x00000001407FAD70
bool sub_00000001407FAD70(const Int3_1407FAD70* pPoint, const Bounds_1407FAD70* pBounds)
{
    if (pBounds->nFlags & 1)
    {
        Int3_1407FAD70 r = AtLeast_1407FAD70(*pPoint, pBounds->tMin);
        if (!AllZero_1407FAD70(r))
            return false;
    }
    if (pBounds->nFlags & 2)
    {
        Int3_1407FAD70 r = AtMost_1407FAD70(*pPoint, pBounds->tMax);
        if (!AllZero_1407FAD70(r))
            return false;
    }
    return true;
}
