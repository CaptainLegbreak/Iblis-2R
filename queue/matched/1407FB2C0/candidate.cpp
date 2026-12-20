// Whether a point is inside a box's bounds: below no enabled minimum (flag 1) and above no enabled maximum (flag 2).
// Each test builds a three-lane mask (all bits set where the point is outside, NaN included) and fails if any lane
// is set.
struct Vector3_1407FB2C0
{
    float x;
    float y;
    float z;
};

struct Mask3_1407FB2C0
{
    int aLanes[3];

    bool Any() const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (aLanes[i] != 0)
                return true;
        }
        return false;
    }
};

// all bits set in each lane where a < b (or the two do not compare)
inline Mask3_1407FB2C0 NotAtLeast(const Vector3_1407FB2C0& a, const Vector3_1407FB2C0& b)
{
    Mask3_1407FB2C0 tMask;
    tMask.aLanes[0] = (a.x >= b.x) - 1;
    tMask.aLanes[1] = (a.y >= b.y) - 1;
    tMask.aLanes[2] = (a.z >= b.z) - 1;
    return tMask;
}

struct Bounds_1407FB2C0
{
    unsigned int nFlags;                // 0x00: 1 minimum, 2 maximum
    char _unk0x04[0x64];
    Vector3_1407FB2C0 tMin;             // 0x68
    Vector3_1407FB2C0 tMax;             // 0x74
};

// 0x00000001407FB2C0
bool sub_00000001407FB2C0(const Vector3_1407FB2C0* pPoint, const Bounds_1407FB2C0* pBounds)
{
    unsigned int nFlags = pBounds->nFlags;
    if (nFlags & 1)
    {
        if (NotAtLeast(*pPoint, pBounds->tMin).Any())
            return false;
    }
    if (nFlags & 2)
    {
        if (NotAtLeast(pBounds->tMax, *pPoint).Any())
            return false;
    }
    return true;
}
