// Returns an image of 4-byte pixels built from a pixel buffer: when the caller holds the only reference the buffer is
// converted in place (0x1410DB760), otherwise into a new buffer; 0x1410BEC20 builds the image from the buffer.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void* (*Alloc_1410BF060)(unsigned long long nSize, unsigned long long nAlign);
extern Alloc_1410BF060 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign);   // 0x00000001407E2F70
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCounted_1410BF060
{
    virtual ~RefCounted_1410BF060();
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C

    RefCounted_1410BF060() : nRefs(0), n0C(0) {}
};
struct Buffer_1410BF060 : RefCounted_1410BF060
{
    unsigned char* pData;                   // 0x10, 16-byte aligned inside the block
    unsigned int nSize;                     // 0x18

    virtual ~Buffer_1410BF060();
    explicit Buffer_1410BF060(unsigned int nBytes)
    {
        pData = (unsigned char*)(((unsigned long long)this + 0x2F) & ~0xFull);
        nSize = nBytes;
    }
    static Buffer_1410BF060* Create(unsigned int nBytes)
    {
        void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(nBytes + 0x2F, 8) : sub_00000001407E2F70(nBytes + 0x2F, 8);
        if (!pMemory)
            return nullptr;
        return new (pMemory) Buffer_1410BF060(nBytes);
    }
};

struct BufferRef_1410BF060
{
    Buffer_1410BF060* p;

    BufferRef_1410BF060() : p(nullptr) {}
    explicit BufferRef_1410BF060(Buffer_1410BF060* pBuffer) : p(pBuffer) { _InterlockedIncrement(&p->nRefs); }
    ~BufferRef_1410BF060()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            Buffer_1410BF060* pBuffer = p;
            pBuffer->~Buffer_1410BF060();
            if (g_0000000141DE7278)
                g_0000000141DE7278(pBuffer, 0);
            else
                sub_00000001407E3030(pBuffer, 0);
        }
    }
};
struct Dims_1410BF060
{
    unsigned int nWidth;                    // 0x00
    unsigned int nHeight;                   // 0x04
    unsigned int nDepth;                    // 0x08

    unsigned int Count() const { return nDepth * nHeight * nWidth; }
};
struct ImageRef_1410BF060
{
    void* p;
};
void sub_00000001410DB760(const unsigned char* pSrc, unsigned char* pDst, unsigned int nSize);   // 0x00000001410DB760
ImageRef_1410BF060* sub_00000001410BEC20(ImageRef_1410BF060* pResult, BufferRef_1410BF060& tBuffer, const Dims_1410BF060& tDims, int nPixelSize, int n5, void* p6);   // 0x00000001410BEC20

// 0x00000001410BF060
ImageRef_1410BF060* sub_00000001410BF060(ImageRef_1410BF060* pResult, BufferRef_1410BF060& tSource, const Dims_1410BF060& tDims, int nFormat, int n5, void* p6)
{
    long nRefs = tSource.p->nRefs;
    unsigned int nCount = tDims.nDepth * tDims.nHeight * tDims.nWidth;
    if (nRefs == 1)
    {
        sub_00000001410DB760(tSource.p->pData, tSource.p->pData, nCount * 4);
        sub_00000001410BEC20(pResult, tSource, tDims, 4, n5, p6);
        return pResult;
    } { void* q_; if (tSource.p->nRefs) q_ = 0; else q_ = (void*)(tSource.p->nRefs); if (q_) { _ReadWriteBarrier(); } }
    Buffer_1410BF060* pBuffer = Buffer_1410BF060::Create(nCount * 4);
    if (!pBuffer)
    {
        pResult->p = nullptr;
        return pResult;
    }
    BufferRef_1410BF060 tCopy(pBuffer);
    sub_00000001410DB760(tSource.p->pData, tCopy.p->pData, tDims.Count() * 4);
    sub_00000001410BEC20(pResult, tCopy, tDims, 4, n5, p6);
    return pResult;
}
