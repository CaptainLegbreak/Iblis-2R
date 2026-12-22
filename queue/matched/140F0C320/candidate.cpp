// 0x0000000140F0C320  copies an array of byte buffers: sizes the outer storage to the source's count, then copies
// each buffer in place, reserving its storage and copying its bytes when the source buffer holds any.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Buffer_0000000140F0C530
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);              // 0x0000000140816520
bool sub_0000000140F0C530(Buffer_0000000140F0C530* pBuffer, unsigned int nCapacity);  // 0x0000000140F0C530

// What is copied, by value: both members are read before either is tested.
struct ByteSpan_140F0C320
{
    const void* pData;
    unsigned int nSize;
};

struct BufferSpan_140F0C320
{
    const Buffer_0000000140F0C530* pData;
    unsigned int nCount;
};

struct BufferCopy_140F0C320 : Buffer_0000000140F0C530
{
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    static void operator delete(void*, void*) noexcept {}

    BufferCopy_140F0C320(const Buffer_0000000140F0C530& tSrc)
    {
        pData = nullptr;
        nCapacity = 0;
        nSize = 0;
        ByteSpan_140F0C320 tBytes = { tSrc.pData, tSrc.nSize };
        Assign(tBytes);
        _ReadWriteBarrier();                // non-original: keeps the zero in its register across the loop
    }

    void Assign(ByteSpan_140F0C320 tBytes)
    {
        if (tBytes.pData && tBytes.nSize && sub_0000000140F0C530(this, tBytes.nSize))
        {
            nSize = tBytes.nSize;
            memcpy(pData, tBytes.pData, tBytes.nSize);
        }
    }
};

// non-original: a condition held in a local and read through a reference, which settles the registers
static __forceinline bool Held(const bool& bValue)
{
    bool bHeld = bValue;
    const bool& r = bHeld;
    return r;
}

static inline void AssignAll(Array_140816520* pThis, BufferSpan_140F0C320 tSource)
{
    if (Held(tSource.pData && tSource.nCount && sub_0000000140816520(pThis, tSource.nCount)))
    {
        pThis->nCount = tSource.nCount;
        Buffer_0000000140F0C530* pDest = (Buffer_0000000140F0C530*)pThis->pData;
        unsigned long long i = 0;
        for (unsigned long long n = tSource.nCount; n; --n)
        {
            const Buffer_0000000140F0C530& tSrc = tSource.pData[i];
            new (&pDest[i]) BufferCopy_140F0C320(tSrc);
            ++i;
        }
    }
}

// 0x0000000140F0C320
Array_140816520* sub_0000000140F0C320(Array_140816520* pThis, const Array_140816520* pSrc)
{
    pThis->pData = nullptr;
    pThis->nCount = 0;
    pThis->nCapacity = 0;
    BufferSpan_140F0C320 tSource = { (const Buffer_0000000140F0C530*)pSrc->pData, pSrc->nCount };
    AssignAll(pThis, tSource);
    return pThis;
}
