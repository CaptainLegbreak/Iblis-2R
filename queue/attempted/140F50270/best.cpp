union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

float sub_0000000140EDB560(void* pArg);   // 0x0000000140EDB560

struct alignas(16) D2Vector4Strc
{
    float f[4];
};

// 0x0000000140F50270
D2Vector4Strc* sub_0000000140F50270(D2Vector4Strc* pResult, void* pArg)
{
    const float fValue = sub_0000000140EDB560(pArg);
    pResult->f[0] = fValue; pResult->f[1] = fValue; pResult->f[2] = fValue; pResult->f[3] = fValue;
    return pResult;
}
