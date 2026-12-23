// iblis: std:c++17
#include <new>
#include <xmmintrin.h>

struct Scalar_141033920
{
    float fValue;

    Scalar_141033920() {}
    Scalar_141033920(float f) : fValue(f) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two.
// 0x0000000141033920
static __declspec(noinline) Scalar_141033920 sub_0000000141033920(const Scalar_141033920& tA, const Scalar_141033920& tB)
{
    return Scalar_141033920(Min(tA.fValue, tB.fValue));
}

struct Scalar_141033940
{
    float fValue;

    Scalar_141033940() {}
    Scalar_141033940(float f) : fValue(f) {}
};

static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two.
// 0x0000000141033940
static __declspec(noinline) Scalar_141033940 sub_0000000141033940(const Scalar_141033940& tA, const Scalar_141033940& tB)
{
    return Scalar_141033940(Max(tA.fValue, tB.fValue));
}

// A block of memory with its size.
struct Block
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08

    Block(const Block& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Stream_14104E080
{
    char aPad00[0x10];
    char aHeader[8];                        // 0x10
    Block tFirst;                           // 0x18
    Block tSecond;                          // 0x28
    Block tThird;                           // 0x38
    Scalar_141033920 vLow;                             // 0x48
    char aPad[0x58 - 0x48 - sizeof(Scalar_141033920)];
    Scalar_141033920 vHigh;                            // 0x58
};

struct View_14104E080
{
    const void* pHeader;                    // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    Scalar_141033920 vMin;                             // 0x28
    Scalar_141033920 vMax;

    __forceinline void Set(const void* pHead, Block t1, Block t2, Block t3, const Scalar_141033920& vLow, const Scalar_141033920& vHigh)
    {
        nCount = t1.nSize;
        pFirst = t1.pData;
        pSecond = t2.pData;
        pThird = t3.pData;
        alignas(4) char aTemp[4];   // non-original: a raw buffer keeps the stack check
        new (aTemp) Scalar_141033920(sub_0000000141033920(vLow, vHigh));
        vMin = *(const Scalar_141033920*)aTemp;
        new (aTemp) Scalar_141033940(sub_0000000141033940((const Scalar_141033940&)vHigh, (const Scalar_141033940&)vLow));
        vMax = *(const Scalar_141033920*)aTemp;
        pHeader = pHead;
        if (t2.nSize != t1.nSize )
            nCount = t1.nSize = t2.nSize  < t1.nSize ? t2.nSize  : t1.nSize;
        if (t3.pData && t3.nSize != t1.nSize * 2)
        {
            if (t3.nSize)
                nCount = t3.nSize / 2 < t1.nSize ? t3.nSize / 2 : t1.nSize;
            else
                pThird = nullptr;
        }
    }
};

// Describes a stream's arrays: the count is cut to what every array holds, and the range's ends are put in order.
struct Object_1410472A0;
struct Work_1410472A0;

// 0x000000014104E080
void sub_000000014104E080(Object_1410472A0* pArg1, Work_1410472A0* pArg2)
{
    const Stream_14104E080* pStream = (const Stream_14104E080*)pArg1;
    View_14104E080* pView = (View_14104E080*)pArg2;
    pView->Set(pStream->aHeader, pStream->tFirst, pStream->tSecond, pStream->tThird, pStream->vLow, pStream->vHigh);
}
