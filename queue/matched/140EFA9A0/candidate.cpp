namespace
{
struct Vec2_140EFA9A0
{
    float v[2];

    Vec2_140EFA9A0() {}
    Vec2_140EFA9A0(float x, float y)
    {
        v[0] = x;
        v[1] = y;
    }
};

struct Curve_140EFA9A0
{
    void* pVtbl;                            // 0x00
    Vec2_140EFA9A0 tRange;                  // 0x08
    char unk0x10[0x4];
    unsigned int nKind;                     // 0x14
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20
    char unk0x24[0xC];
    unsigned int nFirst;                    // 0x30
    char unk0x34[0xC];
    unsigned int nSecond;                   // 0x40

    __declspec(noinline) bool IsReady() const;
    __declspec(noinline) Vec2_140EFA9A0 GetRange() const;
};

// The first and the last value, or zeros when there are none. Defined here, never inlined, so that the registers
// it leaves alone are known.
// 0x0000000140FC3D60
Vec2_140EFA9A0 Curve_140EFA9A0::GetRange() const
{
    return nCount == 0 ? Vec2_140EFA9A0(0.0f, 0.0f) : Vec2_140EFA9A0(pValues[0], pValues[nCount - 1]);
}
template <unsigned int N>
static inline bool Valid(const Curve_140EFA9A0* p)
{
    unsigned int nFirst = p->nFirst, nSecond = p->nSecond;
    unsigned int x = nFirst / N, y = nSecond / N;
    return p->nCount == x && (!y || y == 2 * x) && x * N == nFirst && y * N == nSecond;
}

// Whether the counts of its three arrays belong together. Defined here for the same reason as GetRange.
// 0x0000000140FC3B00
bool Curve_140EFA9A0::IsReady() const
{
    switch (nKind)
    {
    case 1: return Valid<1>(this);
    case 2: return Valid<2>(this);
    case 3: return Valid<3>(this);
    case 4: return Valid<4>(this);
    default: return false;
    }
}
}

struct Box_140EFA9A0
{
    float v[4];

    Box_140EFA9A0();
};
Box_140EFA9A0 sub_0000000140EF5C30(const Curve_140EFA9A0* pCurve);   // 0x0000000140EF5C30
// iblis: differs the curve is seen with its own fields here, and the result as the four floats that it holds
void sub_0000000140782400(void* pPart);   // 0x0000000140782400

struct Object_140EFA9A0
{
    char unk0x000[0x158];
    Curve_140EFA9A0 tCurve;             // 0x158
    char unk0x1A0[0xB8];
    Box_140EFA9A0 tBox;                 // 0x258
    char unk0x268[0x20];
    char tPart[0x8];                    // 0x288
};

// Takes the curve's range and box over when it is ready, then updates the part after them. Always true.
// 0x0000000140EFA9A0
bool sub_0000000140EFA9A0(Object_140EFA9A0* pThis)
{
    Curve_140EFA9A0& tCurve = pThis->tCurve;
    if (tCurve.IsReady())
    {
        tCurve.tRange = tCurve.GetRange();
        pThis->tBox = sub_0000000140EF5C30(&tCurve);
    }
    sub_0000000140782400(pThis->tPart);
    return true;
}
