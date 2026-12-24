// A per-component comparison result: -1 where the comparison holds, else 0.
struct Mask3_140789F10
{
    int a[3];

    bool Any() const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (a[i] != 0)
                return true;
        }
        return false;
    }
};

struct UVec3_140789F10
{
    unsigned int v[3];
};

inline Mask3_140789F10 LessThan(const UVec3_140789F10& tLeft, const UVec3_140789F10& tRight)
{
    Mask3_140789F10 tMask;
    tMask.a[0] = tLeft.v[0] < tRight.v[0] ? -1 : 0;
    tMask.a[1] = tLeft.v[1] < tRight.v[1] ? -1 : 0;
    tMask.a[2] = tLeft.v[2] < tRight.v[2] ? -1 : 0;
    return tMask;
}

// Optional lower and upper limits, each switched on by a flag bit.
struct Limits_140789F10
{
    unsigned int nFlags;                    // 0x00: bit 0 minimum, bit 1 maximum
    char pad04[0x64];
    UVec3_140789F10 tMin;                   // 0x68
    UVec3_140789F10 tMax;                   // 0x74
};

// True when the point is inside every limit that is switched on.
// 0x0000000140789F10
bool sub_0000000140789F10(const UVec3_140789F10* pPoint, const Limits_140789F10* pLimits)
{
    if ((pLimits->nFlags & 1) && LessThan(*pPoint, pLimits->tMin).Any())
        return false;
    if ((pLimits->nFlags & 2) && LessThan(pLimits->tMax, *pPoint).Any())
        return false;
    return true;
}
