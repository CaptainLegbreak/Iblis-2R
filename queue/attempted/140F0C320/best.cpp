// 0x0000000140F0C320  copies an array of byte buffers: sizes the outer storage to the source's count, then copies
// each buffer in place, reserving its storage and copying its bytes when the source buffer holds any.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Buffer_0000000140F0C530
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);              // 0x0000000140816520
bool sub_0000000140F0C530(Buffer_0000000140F0C530* pBuffer, unsigned int nCapacity);  // 0x0000000140F0C530

struct BufferCopy_140F0C320 : Buffer_0000000140F0C530
{
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    static void operator delete(void*, void*) noexcept {}
    BufferCopy_140F0C320(const Buffer_0000000140F0C530& tSrc)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        Assign(tSrc);
    }

    void Assign(const Buffer_0000000140F0C530& tSrc)
    {
        nSize = 0;
        const void* pSrcData = tSrc.pData;
        unsigned int nBytes = tSrc.nSize;
        if (pSrcData && nBytes && sub_0000000140F0C530(this, nBytes))
        {
            nSize = nBytes;
            memcpy(pData, pSrcData, nBytes);
        }
    }
};

// 0x0000000140F0C320
Array_140816520* sub_0000000140F0C320(Array_140816520* pThis, const Array_140816520* pSrc)
{
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    const Buffer_0000000140F0C530* pSrcData = (const Buffer_0000000140F0C530*)pSrc->pData;
    unsigned int nCount = pSrc->nSize;
    if (pSrcData && nCount && sub_0000000140816520(pThis, nCount))
    {
        pThis->nSize = nCount;
        Buffer_0000000140F0C530* pDest = (Buffer_0000000140F0C530*)pThis->pData;
        for (unsigned long long n = nCount; n; --n, ++pDest, ++pSrcData)
            new (pDest) BufferCopy_140F0C320(*pSrcData);
    }
    return pThis;
}
