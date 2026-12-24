#include <new>
#include <xmmintrin.h>
struct Vec2_140F42A30
{
    float x;
    float y;

    Vec2_140F42A30() {}
    Vec2_140F42A30(float x_, float y_) : x(x_), y(y_) {}
};

static __forceinline float Max_140F42A30(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two in each component.
// 0x0000000140F42A30
static __declspec(noinline) Vec2_140F42A30 sub_0000000140F42A30(const Vec2_140F42A30& tA, const Vec2_140F42A30& tB)
{
    Vec2_140F42A30 t;
    t.x = Max_140F42A30(tA.x, tB.x);
    t.y = Max_140F42A30(tA.y, tB.y);
    return t;
}

void sub_0000000140794860(unsigned long long* begin, unsigned long long value, unsigned int count);   // 0x0000000140794860

extern Vec2_140F42A30 g_0000000141C49110;   // 0x0000000141C49110

struct Size_140F3B490
{
    char _unk0x00[0x60];
    unsigned int nWidth;    // 0x60
    unsigned int nHeight;   // 0x64
};

struct Fill_140F3B490
{
    unsigned long long* pData;   // 0x00
    unsigned int nCount;         // 0x08
    int nStride;                 // 0x0C
};

// 0x0000000140F3B490
bool sub_0000000140F3B490(Size_140F3B490* pSize, Fill_140F3B490* pFill)
{
    unsigned long long* pData = pFill->pData;
    unsigned int nCount = pFill->nCount;
    if (pData == nullptr || nCount == 0 || pFill->nStride != 8)
        return false;

    Vec2_140F42A30 tSize((float)pSize->nWidth, (float)pSize->nHeight);
    unsigned char aValue[8];   // non-original: a raw buffer keeps the stack check
    new (aValue) Vec2_140F42A30(sub_0000000140F42A30(tSize, g_0000000141C49110));
    sub_0000000140794860(pData, *(unsigned long long*)aValue, nCount);
    return true;
}
