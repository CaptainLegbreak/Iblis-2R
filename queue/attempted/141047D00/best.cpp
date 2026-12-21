union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_set_ps1(float fValue);
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);

struct Vec4_141047D00
{
    float x;
    float y;
    float z;
    float w;
};

// A float value stack whose top values are read as one vector of 1 to 4 components.
struct FloatStack_141047D00
{
    char pad00[0x14];
    int nComponents;                        // 0x14
    char pad18[0x10];
    float* pValues;                         // 0x28
    unsigned int nTop;                      // 0x30

    Vec4_141047D00 GetTop();
};

// Reads the top nComponents values as a vector: one value is splatted, two are repeated, three get w = 0.
// 0x0000000141047D00
Vec4_141047D00 FloatStack_141047D00::GetTop()
{
    Vec4_141047D00 tResult;
    if (nComponents == 1)
    {
        _mm_storeu_ps(&tResult.x, _mm_set_ps1(pValues[nTop - 1]));
        return tResult;
    }
    unsigned int nTop1 = nTop - 1;
    unsigned int nTop2 = nTop - 2;
    if (nComponents == 2)
    {
        tResult.x = pValues[nTop2];
        tResult.y = pValues[nTop1];
        tResult.z = pValues[nTop2];
        tResult.w = pValues[nTop1];
        return tResult;
    }
    unsigned int nTop3 = nTop - 3;
    if (nComponents == 3)
    {
        tResult.x = pValues[nTop3];
        tResult.y = pValues[nTop2];
        tResult.z = pValues[nTop1];
        tResult.w = 0.0f;
        return tResult;
    }
    tResult.x = pValues[nTop - 4];
    tResult.y = pValues[nTop3];
    tResult.z = pValues[nTop2];
    tResult.w = pValues[nTop1];
    return tResult;
}
