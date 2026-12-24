struct Vec2_140FC3D60
{
    float v[2];

    Vec2_140FC3D60() {}
    Vec2_140FC3D60(float x, float y)
    {
        v[0] = x;
        v[1] = y;
    }
};

namespace
{
// Internal linkage so the compiler knows which registers the call leaves alone, as the linker did.
struct Curve_140FC3D60
{
    char unk0x00[0x08];
    Vec2_140FC3D60 tRange;                  // 0x08
    char unk0x10[0x18 - 0x10];
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20

    // The first and the last value, or zeros when there are none.
    // 0x0000000140FC3D60
    __declspec(noinline) Vec2_140FC3D60 GetRange() const
    {
        return nCount == 0 ? Vec2_140FC3D60(0.0f, 0.0f) : Vec2_140FC3D60(pValues[0], pValues[nCount - 1]);
    }
};
}

struct Owner_140FC05B0
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
    char unk0x16[0x50 - 0x16];
    Curve_140FC3D60 tCurve;                 // 0x50

    bool UpdateRange();
};

// Clears flag 8, then caches the curve's first and last values.
// 0x0000000140FC05B0
bool Owner_140FC05B0::UpdateRange()
{
    nFlags &= ~8;
    Curve_140FC3D60* pCurve = &tCurve;
    pCurve->tRange = pCurve->GetRange();
    return true;
}
