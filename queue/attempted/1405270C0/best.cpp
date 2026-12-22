#include <emmintrin.h>
#include <new>

struct Value16_1401F2220
{
    unsigned long long a[2];
};
extern Value16_1401F2220 g_00000001419966E8;   // 0x00000001419966E8

struct Settings_1405270C0
{
    char pad00[0x14];
    int n14;
};
extern Settings_1405270C0* g_0000000141D706C8;   // 0x0000000141D706C8

struct __declspec(align(16)) Color_1405270C0
{
    union
    {
        __m128 v;
        __m128i i;
        float f[4];
    };

    __forceinline Color_1405270C0() { i = _mm_castps_si128(_mm_loadu_ps((const float*)&g_00000001419966E8)); }
    __forceinline explicit Color_1405270C0(float a) { v = _mm_setzero_ps(); f[3] = a; }
};

struct __declspec(align(16)) Vec4_1405270C0
{
    float x, y, z, w;

    Vec4_1405270C0() {}
    Vec4_1405270C0(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
};

struct Style_1405270C0
{
    Color_1405270C0 aColors[4];             // 0x00
    int n40;                                // 0x40
    bool b44;                               // 0x44
    void* p48;                              // 0x48
    int n50;                                // 0x50

    __forceinline Style_1405270C0() : n40(3), b44(true), p48(nullptr), n50(0) {}
};

void sub_00000001405261F0(void* p1, void* p2, void* p3, int n4, const Style_1405270C0* pStyle, bool b6);   // 0x00000001405261F0

// Draws with a black style whose opacity depends on a setting.
// 0x00000001405270C0
void sub_00000001405270C0(void* p1, void* p2, void* p3)
{
    Style_1405270C0 tStyle;
    float fAlpha = (float)(g_0000000141D706C8->n14 ? 0xC0 : 0xFF) / 255.0f;
    for (Color_1405270C0* p = tStyle.aColors; p != tStyle.aColors + 4; ++p)
    {
        p->i = {}; p->f[3] = fAlpha;
    }
    sub_00000001405261F0(p1, p2, p3, 0, &tStyle, true);
}
