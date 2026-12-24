// Fills a set of three transforms with identity matrices (the rest cleared) and the all-layers mask 0xFFFFF.
#include <string.h>

union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" void _mm_storeu_ps(float* p, __m128 v);

extern const __m128 g_00000001415C3590;   // 0x00000001415C3590
extern const __m128 g_00000001415C35A0;   // 0x00000001415C35A0
extern const __m128 g_00000001415C35B0;   // 0x00000001415C35B0
extern const __m128 g_00000001415C35C0;   // 0x00000001415C35C0

struct Float4x4_14053ED70
{
    float m[4][4];

    void SetIdentity()
    {
        _mm_storeu_ps(m[0], g_00000001415C3590);
        _mm_storeu_ps(m[1], g_00000001415C35A0);
        _mm_storeu_ps(m[2], g_00000001415C35B0);
        _mm_storeu_ps(m[3], g_00000001415C35C0);
    }
};

struct Transforms_14053ED70
{
    Float4x4_14053ED70 tFirst;              // 0x00
    Float4x4_14053ED70 tSecond;             // 0x40
    Float4x4_14053ED70 tThird;              // 0x80
    unsigned int nMask;                     // 0xC0
    char unk0xC4[0xD0 - 0xC4];
};

// 0x000000014053ED70
void sub_000000014053ED70(void* pUnused, Transforms_14053ED70* pOut)
{
    (void)pUnused;
    memset(pOut, 0, sizeof(*pOut));
    pOut->tFirst.SetIdentity();
    pOut->tSecond.SetIdentity();
    pOut->tThird.SetIdentity();
    pOut->nMask = 0xFFFFF;
}
