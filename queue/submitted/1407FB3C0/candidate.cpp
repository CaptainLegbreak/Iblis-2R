// True if the four values lie inside the limits that are set: at least the minimum (flag 1, at 0x68) and at most
// the maximum (flag 2, at 0x78), component by component.

struct Vector4_1407FB3C0
{
    float a[4];
};

struct Mask4_1407FB3C0
{
    int a[4];

    // -1 in each component where tLeft is less than tRight.
    Mask4_1407FB3C0(const Vector4_1407FB3C0& tLeft, const Vector4_1407FB3C0& tRight)
    {
        for (unsigned int i = 0; i < 4; ++i)
            a[i] = tLeft.a[i] >= tRight.a[i] ? 0 : -1;
    }

    bool IsZero() const
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (a[i] != 0)
                return false;
        }
        return true;
    }
};

struct Limits_1407FB3C0
{
    unsigned int nFlags;                // 0x00
    char aUnknown04[0x68 - 0x04];
    Vector4_1407FB3C0 tMin;             // 0x68
    Vector4_1407FB3C0 tMax;             // 0x78
};

// 0x00000001407FB3C0
bool sub_00000001407FB3C0(const Vector4_1407FB3C0* pValue, const Limits_1407FB3C0* pLimits)
{
    unsigned int nFlags = pLimits->nFlags;
    if ((nFlags & 1) && !Mask4_1407FB3C0(*pValue, pLimits->tMin).IsZero())
        return false;
    if ((nFlags & 2) && !Mask4_1407FB3C0(pLimits->tMax, *pValue).IsZero())
        return false;
    return true;
}
