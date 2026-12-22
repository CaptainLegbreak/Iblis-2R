struct Vec2_141048030
{
    float v[2];

    Vec2_141048030() {}
    Vec2_141048030(float x, float y)
    {
        v[0] = x;
        v[1] = y;
    }
};

namespace
{
// Internal linkage so the compiler knows which registers the call leaves alone, as the linker did.
struct Curve_141048030
{
    char unk0x00[0x08];
    Vec2_141048030 tRange;                  // 0x08
    char unk0x10[0x18 - 0x10];
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20

    // The first and the last value, or zeros when there are none.
    // 0x0000000141048030
    __declspec(noinline) Vec2_141048030 GetRange() const
    {
        return nCount == 0 ? Vec2_141048030(0.0f, 0.0f) : Vec2_141048030(pValues[0], pValues[nCount - 1]);
    }
};
}

struct Owner_141044880
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
    char unk0x16[0x50 - 0x16];
    Curve_141048030 tCurve;                 // 0x50

    bool UpdateRange();
};

// Clears flag 8, then caches the curve's first and last values.
// 0x0000000141044880
bool Owner_141044880::UpdateRange()
{
    nFlags &= ~8;
    Curve_141048030* pCurve = &tCurve;
    pCurve->tRange = pCurve->GetRange();
    return true;
}
