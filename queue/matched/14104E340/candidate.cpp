// iblis: std:c++17
#include <new>
#include <xmmintrin.h>

struct Vector4
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
    float fW;   // 0x0C

    Vector4() {}
};

inline float MinFloat(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float MaxFloat(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// 0x0000000140F5CB70
static __declspec(noinline) Vector4 sub_0000000140F5CB70(const Vector4& a, const Vector4& b)
{
    Vector4 tResult;
    tResult.fX = MinFloat(a.fX, b.fX);
    tResult.fY = MinFloat(a.fY, b.fY);
    tResult.fZ = MinFloat(a.fZ, b.fZ);
    tResult.fW = MinFloat(a.fW, b.fW);
    return tResult;
}

// 0x0000000140F5CBC0
static __declspec(noinline) Vector4 sub_0000000140F5CBC0(const Vector4& a, const Vector4& b)
{
    Vector4 tResult;
    tResult.fX = MaxFloat(a.fX, b.fX);
    tResult.fY = MaxFloat(a.fY, b.fY);
    tResult.fZ = MaxFloat(a.fZ, b.fZ);
    tResult.fW = MaxFloat(a.fW, b.fW);
    return tResult;
}

// A block of memory with its size.
struct Block
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08

    Block(const Block& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Stream_14104E340
{
    char aPad00[0x10];
    char aHeader[8];                        // 0x10
    Block tFirst;                           // 0x18
    Block tSecond;                          // 0x28
    Block tThird;                           // 0x38
    Vector4 vLow;                             // 0x48
    Vector4 vHigh;                            // 0x58
};

struct View_14104E340
{
    const void* pHeader;                    // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    Vector4 vMin;                             // 0x28
    Vector4 vMax;

    __forceinline void Set(const void* pHead, Block t1, Block t2, Block t3, const Vector4& vLow, const Vector4& vHigh)
    {
        nCount = t1.nSize;
        pFirst = t1.pData;
        pSecond = t2.pData;
        pThird = t3.pData;
        alignas(8) char aTemp[16];   // non-original: a raw buffer keeps the stack check
        new (aTemp) Vector4(sub_0000000140F5CB70(vLow, vHigh));
        vMin = *(const Vector4*)aTemp;
        new (aTemp) Vector4(sub_0000000140F5CBC0(vHigh, vLow));
        vMax = *(const Vector4*)aTemp;
        pHeader = pHead;
        if (t2.nSize != t1.nSize * 4)
            nCount = t1.nSize = t2.nSize / 4 < t1.nSize ? t2.nSize / 4 : t1.nSize;
        if (t3.pData && t3.nSize != t1.nSize * 8)
        {
            if (t3.nSize)
                nCount = t3.nSize / 8 < t1.nSize ? t3.nSize / 8 : t1.nSize;
            else
                pThird = nullptr;
        }
    }
};

// Describes a stream's arrays: the count is cut to what every array holds, and the range's ends are put in order.
// 0x000000014104E340
void sub_000000014104E340(const Stream_14104E340* pStream, View_14104E340* pView)
{
    pView->Set(pStream->aHeader, pStream->tFirst, pStream->tSecond, pStream->tThird, pStream->vLow, pStream->vHigh);
}
