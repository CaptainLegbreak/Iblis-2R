// A two-component unsigned vector whose comparisons give a mask per component.
struct Mask2_140789E60
{
    int a[2];

    __forceinline Mask2_140789E60(int x, int y)
    {
        a[0] = x;
        a[1] = y;
    }

    __forceinline bool Any() const
    {
        for (unsigned int i = 0; i < 2; ++i)
        {
            if (a[i] != 0)
                return true;
        }
        return false;
    }
};

struct UVec2_140789E60
{
    unsigned int a[2];
};

static __forceinline Mask2_140789E60 operator<(const UVec2_140789E60& l, const UVec2_140789E60& r)
{
    return Mask2_140789E60(-(int)(l.a[0] < r.a[0]), -(int)(l.a[1] < r.a[1]));
}

struct Limits_140789E60
{
    unsigned int nFlags;                    // 0x00: 1 = check the minimum, 2 = check the maximum
    char pad04[0x64];
    UVec2_140789E60 tMin;                   // 0x68
    UVec2_140789E60 tMax;                   // 0x70
};

// True when the size is within the limits that are enabled.
// 0x0000000140789E60
bool sub_0000000140789E60(const UVec2_140789E60* pSize, const Limits_140789E60* pLimits)
{
    const unsigned int nFlags = pLimits->nFlags;
    if ((nFlags & 1) && (*pSize < pLimits->tMin).Any())
        return false;
    if ((nFlags & 2) && (pLimits->tMax < *pSize).Any())
        return false;
    return true;
}
