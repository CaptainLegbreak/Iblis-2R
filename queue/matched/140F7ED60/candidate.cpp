namespace
{
struct Vec2_140F7ED60
{
    float v[2];

    Vec2_140F7ED60() {}
    Vec2_140F7ED60(float x, float y)
    {
        v[0] = x;
        v[1] = y;
    }
};

struct Curve_140F7ED60
{
    void* pVtbl;                            // 0x00
    Vec2_140F7ED60 tRange;                  // 0x08
    char unk0x10[0x4];
    unsigned int nKind;                     // 0x14
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20
    char unk0x24[0xC];
    unsigned int nFirst;                    // 0x30
    char unk0x34[0xC];
    unsigned int nSecond;                   // 0x40

    __declspec(noinline) bool IsReady() const;
    __declspec(noinline) Vec2_140F7ED60 GetRange() const;
};

// The first and the last value, or zeros when there are none. Defined here, never inlined, so that the registers
// it leaves alone are known.
// 0x0000000141048030
Vec2_140F7ED60 Curve_140F7ED60::GetRange() const
{
    return nCount == 0 ? Vec2_140F7ED60(0.0f, 0.0f) : Vec2_140F7ED60(pValues[0], pValues[nCount - 1]);
}
template <unsigned int N>
static inline bool Valid(const Curve_140F7ED60* p)
{
    unsigned int nFirst = p->nFirst, nSecond = p->nSecond;
    unsigned int x = nFirst / N, y = nSecond / N;
    return p->nCount == x && (!y || y == 2 * x) && x * N == nFirst && y * N == nSecond;
}

// Whether the counts of its three arrays belong together. Defined here for the same reason as GetRange.
// 0x0000000141047DD0
bool Curve_140F7ED60::IsReady() const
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

struct Box_140F7ED60
{
    float v[4];

    Box_140F7ED60();
};
Box_140F7ED60 sub_0000000140F79F60(const Curve_140F7ED60* pCurve);   // 0x0000000140F79F60
// iblis: differs the curve is seen with its own fields here, and the result as the four floats that it holds
void sub_00000001407F3520(void* pPart);   // 0x00000001407F3520

struct Object_140F7ED60
{
    char unk0x000[0x1D8];
    Curve_140F7ED60 tCurve;             // 0x1D8
    char unk0x220[0x48];
    Box_140F7ED60 tBox;                 // 0x268
    char unk0x278[0x10];
    char tPart[0x8];                    // 0x288
};

// Takes the curve's range and box over when it is ready, then updates the part after them. Always true.
// 0x0000000140F7ED60
bool sub_0000000140F7ED60(Object_140F7ED60* pThis)
{
    Curve_140F7ED60& tCurve = pThis->tCurve;
    if (tCurve.IsReady())
    {
        tCurve.tRange = tCurve.GetRange();
        pThis->tBox = sub_0000000140F79F60(&tCurve);
    }
    sub_00000001407F3520(pThis->tPart);
    return true;
}
