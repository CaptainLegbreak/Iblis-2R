// iblis: std:c++17
#include <new>
#include <xmmintrin.h>

struct Scalar_140FAF650
{
    float fValue;

    Scalar_140FAF650() {}
    Scalar_140FAF650(float f) : fValue(f) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two.
// 0x0000000140FAF650
static __declspec(noinline) Scalar_140FAF650 sub_0000000140FAF650(const Scalar_140FAF650& tA, const Scalar_140FAF650& tB)
{
    return Scalar_140FAF650(Min(tA.fValue, tB.fValue));
}

struct Scalar_140FAF670
{
    float fValue;

    Scalar_140FAF670() {}
    Scalar_140FAF670(float f) : fValue(f) {}
};

static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two.
// 0x0000000140FAF670
static __declspec(noinline) Scalar_140FAF670 sub_0000000140FAF670(const Scalar_140FAF670& tA, const Scalar_140FAF670& tB)
{
    return Scalar_140FAF670(Max(tA.fValue, tB.fValue));
}

// A block of memory with its size.
struct Block
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08

    Block(const Block& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Stream_140FC9DB0
{
    char aPad00[0x10];
    char aHeader[8];                        // 0x10
    Block tFirst;                           // 0x18
    Block tSecond;                          // 0x28
    Block tThird;                           // 0x38
    Scalar_140FAF650 vLow;                             // 0x48
    char aPad[0x58 - 0x48 - sizeof(Scalar_140FAF650)];
    Scalar_140FAF650 vHigh;                            // 0x58
};

struct View_140FC9DB0
{
    const void* pHeader;                    // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    Scalar_140FAF650 vMin;                             // 0x28
    Scalar_140FAF650 vMax;

    __forceinline void Set(const void* pHead, Block t1, Block t2, Block t3, const Scalar_140FAF650& vLow, const Scalar_140FAF650& vHigh)
    {
        nCount = t1.nSize;
        pFirst = t1.pData;
        pSecond = t2.pData;
        pThird = t3.pData;
        alignas(4) char aTemp[4];   // non-original: a raw buffer keeps the stack check
        new (aTemp) Scalar_140FAF650(sub_0000000140FAF650(vLow, vHigh));
        vMin = *(const Scalar_140FAF650*)aTemp;
        new (aTemp) Scalar_140FAF670(sub_0000000140FAF670((const Scalar_140FAF670&)vHigh, (const Scalar_140FAF670&)vLow));
        vMax = *(const Scalar_140FAF650*)aTemp;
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
struct Object_140FC2FD0;
struct Work_140FC2FD0;

// 0x0000000140FC9DB0
void sub_0000000140FC9DB0(Object_140FC2FD0* pArg1, Work_140FC2FD0* pArg2)
{
    const Stream_140FC9DB0* pStream = (const Stream_140FC9DB0*)pArg1;
    View_140FC9DB0* pView = (View_140FC9DB0*)pArg2;
    pView->Set(pStream->aHeader, pStream->tFirst, pStream->tSecond, pStream->tThird, pStream->vLow, pStream->vHigh);
}
