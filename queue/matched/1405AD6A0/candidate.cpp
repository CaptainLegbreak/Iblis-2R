// Fills a set of three transforms with identity matrices (the rest cleared) and the all-layers mask 0xFFFFF.
#include <string.h>

union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" void _mm_storeu_ps(float* p, __m128 v);

extern const __m128 g_00000001416A9550;   // 0x00000001416A9550
extern const __m128 g_00000001416A9560;   // 0x00000001416A9560
extern const __m128 g_00000001416A9570;   // 0x00000001416A9570
extern const __m128 g_00000001416A9580;   // 0x00000001416A9580

struct Float4x4_1405AD6A0
{
    float m[4][4];

    void SetIdentity()
    {
        _mm_storeu_ps(m[0], g_00000001416A9550);
        _mm_storeu_ps(m[1], g_00000001416A9560);
        _mm_storeu_ps(m[2], g_00000001416A9570);
        _mm_storeu_ps(m[3], g_00000001416A9580);
    }
};

struct Transforms_1405AD6A0
{
    Float4x4_1405AD6A0 tFirst;              // 0x00
    Float4x4_1405AD6A0 tSecond;             // 0x40
    Float4x4_1405AD6A0 tThird;              // 0x80
    unsigned int nMask;                     // 0xC0
    char unk0xC4[0xD0 - 0xC4];
};

// 0x00000001405AD6A0
void sub_00000001405AD6A0(void* pUnused, Transforms_1405AD6A0* pOut)
{
    (void)pUnused;
    memset(pOut, 0, sizeof(*pOut));
    pOut->tFirst.SetIdentity();
    pOut->tSecond.SetIdentity();
    pOut->tThird.SetIdentity();
    pOut->nMask = 0xFFFFF;
}
