// 0x00000001410C3D40  expands a one-byte-per-pixel image into a new reference-counted RGBA buffer: the buffer is
// one allocation (header, then pixel data aligned to 16 bytes), each grey byte becomes R = G = B with alpha 0xFF.
// Returns the buffer (null when the allocation fails).

extern "C" long _InterlockedIncrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50

struct Buffer_1410C3D40
{
    const void* pVtbl;                  // 0x00
    volatile long nRefs;                // 0x08
    int nUnk0C;                         // 0x0C
    unsigned char* pData;               // 0x10
    unsigned int nSize;                 // 0x18
};

struct Image_1410C3D40
{
    char aUnk00[0x10];
    const unsigned char* pPixels;       // 0x10
};

struct Dims_1410C3D40
{
    int nWidth;                         // 0x00
    int nHeight;                        // 0x04
    int nDepth;                         // 0x08
};

struct BufferRef_1410C3D40
{
    Buffer_1410C3D40* pBuffer;
};

// 0x00000001410C3D40
BufferRef_1410C3D40* sub_00000001410C3D40(BufferRef_1410C3D40* pResult, Image_1410C3D40* const* ppImage, const Dims_1410C3D40* pDims)
{
    unsigned int nBytes = pDims->nWidth * (pDims->nDepth * pDims->nHeight) * 4;
    unsigned long long nAlloc = nBytes + 0x2F;
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(nAlloc, 8, 0) : sub_00000001407E2F70(nAlloc, 8, 0);
    Buffer_1410C3D40* pBuffer = (Buffer_1410C3D40*)pMemory;
    if (!pBuffer)
    {
        pResult->pBuffer = nullptr;
        return pResult;
    }
    pBuffer->nRefs = 0;
    pBuffer->nUnk0C = 0;
    pBuffer->pVtbl = g_0000000141756F50;
    pBuffer->pData = (unsigned char*)(((unsigned long long)pBuffer + 0x2F) & ~0xFull);
    pBuffer->nSize = nBytes;
    _InterlockedIncrement(&pBuffer->nRefs);
    const unsigned char* pSource = (*ppImage)->pPixels;
    for (unsigned char* p = pBuffer->pData; p < pBuffer->pData + nBytes; p += 4)
    {
        unsigned char nGrey = *pSource++;
        p[0] = nGrey;
        p[1] = nGrey;
        p[2] = nGrey;
        p[3] = 0xFF;
    }
    pResult->pBuffer = pBuffer;
    return pResult;
}
