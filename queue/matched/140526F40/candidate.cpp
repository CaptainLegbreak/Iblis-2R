// Draws with a style whose four colours all take a palette entry's RGB and an alpha from the level, and whose mode
// follows the level.
#include <emmintrin.h>

struct Value16_1401F2220
{
    unsigned long long a[2];
};
extern Value16_1401F2220 g_00000001419966E8;   // 0x00000001419966E8

struct Rgb_140526F40
{
    unsigned char r, g, b;
};

struct Palette_140526F40
{
    char pad000[0x228];
    Rgb_140526F40* pRgb;   // 0x228
};
extern Palette_140526F40* g_0000000141D709D0;   // 0x0000000141D709D0

struct __declspec(align(16)) Color_140526F40
{
    union
    {
        __m128 v;
        __m128i i;
        float f[4];
    };

    __forceinline Color_140526F40() { i = _mm_castps_si128(_mm_loadu_ps((const float*)&g_00000001419966E8)); }
};

struct Style_140526F40
{
    Color_140526F40 aColors[4];             // 0x00
    int nMode;                              // 0x40
    bool b44;                               // 0x44
    void* p48;                              // 0x48
    int n50;                                // 0x50

    __forceinline explicit Style_140526F40(bool b) : nMode(3), b44(b), p48(nullptr), n50(0) {}
};

// The alpha for a level, kept out of line; internal linkage lets the compiler keep values in volatile registers
// across the call, as LTCG did.
static __declspec(noinline) float sub_000000014051F080(int);
// 0x000000014051F080
static float sub_000000014051F080(int nLevel)
{
    float fScale = 1.0f;
    switch (nLevel)
    {
    case 0:
        fScale = 0.25f;
        break;
    case 1:
        fScale = 0.5f;
        break;
    case 2:
        fScale = 0.75f;
        break;
    }

    return fScale;
}

// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) void sub_00000001405261F0(void* p1, int n2, int n3, int n4, const Style_140526F40* pStyle, bool b6);   // 0x00000001405261F0

// 0x0000000140526F40
void sub_0000000140526F40(void* p1, int n2, int n3, int n4, int nLevel, int nColor)
{
    Style_140526F40 tStyle(false);

    float r = (float)g_0000000141D709D0->pRgb[nColor].r / 255.0f;
    float g = (float)g_0000000141D709D0->pRgb[nColor].g / 255.0f;
    float b = (float)g_0000000141D709D0->pRgb[nColor].b / 255.0f;
    float a = sub_000000014051F080(nLevel);
    for (Color_140526F40* p = tStyle.aColors; p != tStyle.aColors + 4; ++p)
    {
        p->f[0] = r;
        p->f[1] = g;
        p->f[2] = b;
        p->f[3] = a;
    }

    int nMode = 0;
    switch (nLevel)
    {
    case 3:
        nMode = 1;
        break;
    case 4:
        nMode = 2;
        break;
    case 5:
    case 7:
        break;
    case 0:
    case 1:
    case 2:
    case 6:
    default:
        nMode = 3;
        break;
    }
    tStyle.nMode = nMode;

    const Style_140526F40& rStyle = tStyle;
    sub_00000001405261F0(p1, n2, n3, 0, &rStyle, false);
}
