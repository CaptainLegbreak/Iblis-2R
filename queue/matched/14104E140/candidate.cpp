// iblis: std:c++17
#include <new>
#include <xmmintrin.h>

struct Vec2_1410338F0
{
    float x, y;

    Vec2_1410338F0() {}
    Vec2_1410338F0(float fX, float fY) : x(fX), y(fY) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two in each component.
// 0x00000001410338F0
static __declspec(noinline) Vec2_1410338F0 sub_00000001410338F0(const Vec2_1410338F0& tA, const Vec2_1410338F0& tB)
{
    Vec2_1410338F0 t;
    t.x = Min(tA.x, tB.x);
    t.y = Min(tA.y, tB.y);
    return t;
}

struct Vec2_140FC6D00
{
    float x, y;

    Vec2_140FC6D00() {}
    Vec2_140FC6D00(float fX, float fY) : x(fX), y(fY) {}
};

static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two in each component.
// 0x0000000140FC6D00
static __declspec(noinline) Vec2_140FC6D00 sub_0000000140FC6D00(const Vec2_140FC6D00& tA, const Vec2_140FC6D00& tB)
{
    Vec2_140FC6D00 t;
    t.x = Max(tA.x, tB.x);
    t.y = Max(tA.y, tB.y);
    return t;
}

// A block of memory with its size.
struct Block
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08

    Block(const Block& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Stream_14104E140
{
    char aPad00[0x10];
    char aHeader[8];                        // 0x10
    Block tFirst;                           // 0x18
    Block tSecond;                          // 0x28
    Block tThird;                           // 0x38
    Vec2_1410338F0 vLow;                             // 0x48
    char aPad[0x58 - 0x48 - sizeof(Vec2_1410338F0)];
    Vec2_1410338F0 vHigh;                            // 0x58
};

struct View_14104E140
{
    const void* pHeader;                    // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    Vec2_1410338F0 vMin;                             // 0x28
    Vec2_1410338F0 vMax;

    __forceinline void Set(const void* pHead, Block t1, Block t2, Block t3, const Vec2_1410338F0& vLow, const Vec2_1410338F0& vHigh)
    {
        nCount = t1.nSize;
        pFirst = t1.pData;
        pSecond = t2.pData;
        pThird = t3.pData;
        alignas(8) char aTemp[8];   // non-original: a raw buffer keeps the stack check
        new (aTemp) Vec2_1410338F0(sub_00000001410338F0(vLow, vHigh));
        vMin = *(const Vec2_1410338F0*)aTemp;
        new (aTemp) Vec2_140FC6D00(sub_0000000140FC6D00((const Vec2_140FC6D00&)vHigh, (const Vec2_140FC6D00&)vLow));
        vMax = *(const Vec2_1410338F0*)aTemp;
        pHeader = pHead;
        if (t2.nSize != t1.nSize * 2)
            nCount = t1.nSize = t2.nSize / 2 < t1.nSize ? t2.nSize / 2 : t1.nSize;
        if (t3.pData && t3.nSize != t1.nSize * 4)
        {
            if (t3.nSize)
                nCount = t3.nSize / 4 < t1.nSize ? t3.nSize / 4 : t1.nSize;
            else
                pThird = nullptr;
        }
    }
};

// Describes a stream's arrays: the count is cut to what every array holds, and the range's ends are put in order.
struct Image_141047340;
struct Scratch_141047340;

// 0x000000014104E140
void sub_000000014104E140(Image_141047340* pImage, Scratch_141047340* pScratch)
{
    const Stream_14104E140* pStream = (const Stream_14104E140*)pImage;
    View_14104E140* pView = (View_14104E140*)pScratch;
    pView->Set(pStream->aHeader, pStream->tFirst, pStream->tSecond, pStream->tThird, pStream->vLow, pStream->vHigh);
}
