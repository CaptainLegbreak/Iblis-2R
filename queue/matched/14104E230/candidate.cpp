// iblis: std:c++17
#include <new>
#include <xmmintrin.h>

struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08

    Vector3() {}
};

inline float MinFloat(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
inline float MaxFloat(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// 0x0000000140943F50
static __declspec(noinline) Vector3 sub_0000000140943F50(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.fX = MinFloat(a.fX, b.fX);
    tResult.fY = MinFloat(a.fY, b.fY);
    tResult.fZ = MinFloat(a.fZ, b.fZ);
    return tResult;
}

// 0x0000000140943F90
static __declspec(noinline) Vector3 sub_0000000140943F90(const Vector3& a, const Vector3& b)
{
    Vector3 tResult;
    tResult.fX = MaxFloat(a.fX, b.fX);
    tResult.fY = MaxFloat(a.fY, b.fY);
    tResult.fZ = MaxFloat(a.fZ, b.fZ);
    return tResult;
}

// A block of memory with its size.
struct Block
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08

    Block(const Block& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Stream_14104E230
{
    char aPad00[0x10];
    char aHeader[8];                        // 0x10
    Block tFirst;                           // 0x18
    Block tSecond;                          // 0x28
    Block tThird;                           // 0x38
    Vector3 vLow;                             // 0x48
    float fPad54;                           // 0x54
    Vector3 vHigh;                            // 0x58
};

struct View_14104E230
{
    const void* pHeader;                    // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    Vector3 vMin;                             // 0x28
    Vector3 vMax;

    __forceinline void Set(const void* pHead, Block t1, Block t2, Block t3, const Vector3& vLow, const Vector3& vHigh)
    {
        nCount = t1.nSize;
        pFirst = t1.pData;
        pSecond = t2.pData;
        pThird = t3.pData;
        alignas(4) char aTemp[12];   // non-original: a raw buffer keeps the stack check
        new (aTemp) Vector3(sub_0000000140943F50(vLow, vHigh));
        vMin = *(const Vector3*)aTemp;
        new (aTemp) Vector3(sub_0000000140943F90(vHigh, vLow));
        vMax = *(const Vector3*)aTemp;
        pHeader = pHead;
        if (t2.nSize != t1.nSize * 3)
            nCount = t1.nSize = t2.nSize / 3 < t1.nSize ? t2.nSize / 3 : t1.nSize;
        if (t3.pData && t3.nSize != t1.nSize * 6)
        {
            if (t3.nSize)
                nCount = t3.nSize / 6 < t1.nSize ? t3.nSize / 6 : t1.nSize;
            else
                pThird = nullptr;
        }
    }
};

// Describes a stream's arrays: the count is cut to what every array holds, and the range's ends are put in order.
// 0x000000014104E230
void sub_000000014104E230(const Stream_14104E230* pStream, View_14104E230* pView)
{
    pView->Set(pStream->aHeader, pStream->tFirst, pStream->tSecond, pStream->tThird, pStream->vLow, pStream->vHigh);
}
