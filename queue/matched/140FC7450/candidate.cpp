union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
	unsigned long long m128_u64[2];
	char m128_i8[16];
	short m128_i16[8];
	int m128_i32[4];
	long long m128_i64[2];
	unsigned char m128_u8[16];
	unsigned short m128_u16[8];
	unsigned int m128_u32[4];
};

union __declspec(intrin_type) __declspec(align(16)) __m128i
{
	char m128i_i8[16];
	short m128i_i16[8];
	int m128i_i32[4];
	long long m128i_i64[2];
	unsigned char m128i_u8[16];
	unsigned short m128i_u16[8];
	unsigned int m128i_u32[4];
	unsigned long long m128i_u64[2];
};

extern "C" __m128 _mm_set_ss(float f);
extern "C" __m128i _mm_castps_si128(__m128 v);
extern "C" int _mm_cvtsi128_si32(__m128i v);

static unsigned int FloatBits(float f)
{
	return (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)));
}

namespace {
// 0x0000000140776F10
__declspec(noinline) bool sub_0000000140776F10(float fValue)
{
    if (FloatBits(fValue) == 0x7F800000)
        return false;
    if (FloatBits(fValue) == 0xFF800000)
        return false;
    if ((FloatBits(fValue) & 0x7FFFFFFF) > 0x7F800000)
        return false;
    return true;
}
}

struct Vector_140FC7450
{
    float a[3];                             // 0x00
};
struct Box_140FC7450
{
    Vector_140FC7450 tMin;                  // 0x00
    Vector_140FC7450 tMax;                  // 0x0C
};
struct Settings_140FC7450
{
    int nKind;                              // 0x00
};
// A curve of keys that is about to be sampled.
struct Curve_140FC7450
{
    const Settings_140FC7450* pSettings;    // 0x00
    int nKeys;                              // 0x08
    const float* pKeyTimes;                 // 0x10
    const float* pKeyValues;                // 0x18
    void* p20;                              // 0x20
    Box_140FC7450 tLimits;                  // 0x28
};
void sub_0000000141037E60(Curve_140FC7450* pCurve, void* pOut, const void* pTimes);   // 0x0000000141037E60
void sub_00000001410382B0(Curve_140FC7450* pCurve, void* pOut, const void* pTimes);   // 0x00000001410382B0
void sub_0000000141038920(Curve_140FC7450* pCurve, void* pOut, const void* pTimes);   // 0x0000000141038920
void sub_00000001410392D0(Curve_140FC7450* pCurve, void* pOut, const void* pTimes);   // 0x00000001410392D0
void sub_00000001410395C0(Curve_140FC7450* pCurve, void* pOut, const void* pTimes);   // 0x00000001410395C0
void sub_0000000141039B00(Curve_140FC7450* pCurve, void* pOut, const void* pTimes);   // 0x0000000141039B00

struct Mask_140FC7450
{
    unsigned int a[3];                      // 0x00

    bool Any() const
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (a[i])
                return true;
        }
        return false;
    }
};
// Whether any side of the box is a number.
inline bool HasLimits(const Box_140FC7450& t)
{
    Mask_140FC7450 tMask;
    tMask.a[0] = ((unsigned int)!sub_0000000140776F10(t.tMin.a[0]) - 1) | ((unsigned int)!sub_0000000140776F10(t.tMax.a[0]) - 1);
    tMask.a[1] = ((unsigned int)!sub_0000000140776F10(t.tMin.a[1]) - 1) | ((unsigned int)!sub_0000000140776F10(t.tMax.a[1]) - 1);
    tMask.a[2] = ((unsigned int)!sub_0000000140776F10(t.tMin.a[2]) - 1) | ((unsigned int)!sub_0000000140776F10(t.tMax.a[2]) - 1);
    return tMask.Any();
}

// Samples a curve at a row of times with the routine for its kind; there is one with limits and one without.
// 0x0000000140FC7450
void sub_0000000140FC7450(Curve_140FC7450* pCurve, void* pOut, const void* pTimes)
{
    const int nKind = pCurve->pSettings->nKind;
    const bool bLimits = HasLimits(pCurve->tLimits);
    if (nKind == 2 && pCurve->p20)
    {
        if (bLimits)
            sub_0000000141038920(pCurve, pOut, pTimes);
        else
            sub_0000000141039B00(pCurve, pOut, pTimes);
    }
    else if (nKind != 0)
    {
        if (bLimits)
            sub_00000001410382B0(pCurve, pOut, pTimes);
        else
            sub_00000001410395C0(pCurve, pOut, pTimes);
    }
    else
    {
        if (bLimits)
            sub_0000000141037E60(pCurve, pOut, pTimes);
        else
            sub_00000001410392D0(pCurve, pOut, pTimes);
    } 
}
