// iblis: std:c++17
// Returns an image of 4-byte pixels built from a pixel buffer: when the caller holds the only reference the buffer is
// converted in place (0x1410DB760), otherwise into a new buffer; 0x1410BEC20 builds the image from the buffer.
#include <atomic>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void* (*Alloc_1410BF060)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Alloc_1410BF060 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

struct Place_1410BF060 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410BF060) noexcept { return pWhere; }

extern const char g_0000000141756F50[];   // 0x0000000141756F50

typedef void (*Destroy_1410BF060)(void* pThis, int nFlags);

// A reference-counted block with its pixels stored inline after the header, aligned to 16 bytes.
struct Buffer_1410BF060
{
    const Destroy_1410BF060* pVtbl;         // 0x00
    volatile long nRefs;                    // 0x08
    volatile long nWeak;                    // 0x0C
    unsigned char* pData;                   // 0x10
    unsigned int nSize;                     // 0x18

    explicit Buffer_1410BF060(unsigned int nBytes) : nRefs(0), nWeak(0)
    {
        pVtbl = reinterpret_cast<const Destroy_1410BF060*>(g_0000000141756F50);
        nSize = nBytes;
        pData = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull);
    }
};

struct BufferRef_1410BF060
{
    Buffer_1410BF060* p;

    BufferRef_1410BF060(Buffer_1410BF060* pBuffer) : p(pBuffer)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~BufferRef_1410BF060()
    {
        if (p && (*(std::atomic<long>*)&p->nRefs)-- == 1)
        {
            Buffer_1410BF060* pBuffer = p;
            pBuffer->pVtbl[0](pBuffer, 0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBuffer, 0);
            else
                sub_00000001407E3030(pBuffer, 0);
        }
    }
};
// non-original: the padding keeps the reference in the frame instead of a parameter's home slot
struct PaddedRef_1410BF060 : BufferRef_1410BF060
{
    void* pPad;

    __forceinline PaddedRef_1410BF060(Buffer_1410BF060* pBuffer) : BufferRef_1410BF060(pBuffer) {}
};
struct Dims_1410BF060
{
    unsigned int nWidth;                    // 0x00
    unsigned int nHeight;                   // 0x04
    unsigned int nDepth;                    // 0x08

    unsigned int Count() const { unsigned int d = *(const volatile unsigned int*)&nDepth; return nWidth * (d * nHeight); }
};
struct K_1 { short a, b; };
struct P_1 { int a, b; };
struct ImageRef_1410BF060
{
    void* p;
    ~ImageRef_1410BF060();
};
void sub_00000001410DB760(void* pDest, void* pSource, int nSize);   // 0x00000001410DB760
ImageRef_1410BF060* sub_00000001410BEC20(ImageRef_1410BF060* pResult, BufferRef_1410BF060& tBuffer, const Dims_1410BF060& tDims, int nPixelSize, K_1 n5, P_1 p6);   // 0x00000001410BEC20

inline void* Allocate_1410BF060(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

// 0x00000001410BF060
ImageRef_1410BF060* sub_00000001410BF060(ImageRef_1410BF060* pResult, BufferRef_1410BF060& tSource, const Dims_1410BF060& tDims, int nFormat, K_1 n5, P_1 p6)
{
    const long nRefs = ((std::atomic<long>*)&tSource.p->nRefs)->load(std::memory_order_acquire);
    const unsigned int nCount = tDims.Count();
    if (nRefs == 1)
    {
        sub_00000001410DB760(tSource.p->pData, tSource.p->pData, nCount << 2);
        sub_00000001410BEC20(pResult, tSource, tDims, 4, n5, p6);
        return pResult;
    }
    const unsigned int nBytes = (int)(nCount * sizeof(int));
    Buffer_1410BF060* pBuffer = new (Allocate_1410BF060(nBytes + 0x2F, 8), Place_1410BF060()) Buffer_1410BF060(nBytes);
    if (!pBuffer)
    {
        pResult->p = nullptr;
    }
    else
    {
        PaddedRef_1410BF060 tCopy(pBuffer);
        sub_00000001410DB760(tSource.p->pData, tCopy.p->pData, (int)(tDims.Count() * sizeof(int)));
        sub_00000001410BEC20(pResult, tCopy, tDims, 4, n5, p6);
    }
    return pResult;
}
