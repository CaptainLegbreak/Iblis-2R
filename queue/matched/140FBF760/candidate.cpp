#include <new>
#include <xmmintrin.h>
struct Vec2_140FC6D00
{
    float x;
    float y;

    Vec2_140FC6D00() {}
    Vec2_140FC6D00(float x_, float y_) : x(x_), y(y_) {}
};

static __forceinline float Max_140FC6D00(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two in each component.
// 0x0000000140FC6D00
static __declspec(noinline) Vec2_140FC6D00 sub_0000000140FC6D00(const Vec2_140FC6D00& tA, const Vec2_140FC6D00& tB)
{
    Vec2_140FC6D00 t;
    t.x = Max_140FC6D00(tA.x, tB.x);
    t.y = Max_140FC6D00(tA.y, tB.y);
    return t;
}

void sub_0000000140805980(unsigned long long* begin, unsigned long long value, unsigned int count);   // 0x0000000140805980

extern Vec2_140FC6D00 g_0000000141D382F0;   // 0x0000000141D382F0

struct Size_140FBF760
{
    char _unk0x00[0x60];
    unsigned int nWidth;    // 0x60
    unsigned int nHeight;   // 0x64
};

struct Fill_140FBF760
{
    unsigned long long* pData;   // 0x00
    unsigned int nCount;         // 0x08
    int nStride;                 // 0x0C
};

// 0x0000000140FBF760
bool sub_0000000140FBF760(Size_140FBF760* pSize, Fill_140FBF760* pFill)
{
    unsigned long long* pData = pFill->pData;
    unsigned int nCount = pFill->nCount;
    if (pData == nullptr || nCount == 0 || pFill->nStride != 8)
        return false;

    Vec2_140FC6D00 tSize((float)pSize->nWidth, (float)pSize->nHeight);
    unsigned char aValue[8];   // non-original: a raw buffer keeps the stack check
    new (aValue) Vec2_140FC6D00(sub_0000000140FC6D00(tSize, g_0000000141D382F0));
    sub_0000000140805980(pData, *(unsigned long long*)aValue, nCount);
    return true;
}
