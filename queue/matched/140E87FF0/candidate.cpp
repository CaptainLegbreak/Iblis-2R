// 0x0000000140E87FF0  copies an array of byte buffers: sizes the outer storage to the source's count, then copies
// each buffer in place, reserving its storage and copying its bytes when the source buffer holds any.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Buffer_0000000140E88200
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

struct Array_1407A5400
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);              // 0x00000001407A5400
bool sub_0000000140E88200(Buffer_0000000140E88200* pBuffer, unsigned int nCapacity);  // 0x0000000140E88200

// What is copied, by value: both members are read before either is tested.
struct ByteSpan_140E87FF0
{
    const void* pData;
    unsigned int nSize;
};

struct BufferSpan_140E87FF0
{
    const Buffer_0000000140E88200* pData;
    unsigned int nCount;
};

struct BufferCopy_140E87FF0 : Buffer_0000000140E88200
{
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
    static void operator delete(void*, void*) noexcept {}

    BufferCopy_140E87FF0(const Buffer_0000000140E88200& tSrc)
    {
        pData = nullptr;
        nCapacity = 0;
        nSize = 0;
        ByteSpan_140E87FF0 tBytes = { tSrc.pData, tSrc.nSize };
        Assign(tBytes);
        _ReadWriteBarrier();                // non-original: keeps the zero in its register across the loop
    }

    void Assign(ByteSpan_140E87FF0 tBytes)
    {
        if (tBytes.pData && tBytes.nSize && sub_0000000140E88200(this, tBytes.nSize))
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

static inline void AssignAll(Array_1407A5400* pThis, BufferSpan_140E87FF0 tSource)
{
    if (Held(tSource.pData && tSource.nCount && sub_00000001407A5400(pThis, tSource.nCount)))
    {
        pThis->nCount = tSource.nCount;
        Buffer_0000000140E88200* pDest = (Buffer_0000000140E88200*)pThis->pData;
        unsigned long long i = 0;
        for (unsigned long long n = tSource.nCount; n; --n)
        {
            const Buffer_0000000140E88200& tSrc = tSource.pData[i];
            new (&pDest[i]) BufferCopy_140E87FF0(tSrc);
            ++i;
        }
    }
}

// 0x0000000140E87FF0
Array_1407A5400* sub_0000000140E87FF0(Array_1407A5400* pThis, const Array_1407A5400* pSrc)
{
    pThis->pData = nullptr;
    pThis->nCount = 0;
    pThis->nCapacity = 0;
    BufferSpan_140E87FF0 tSource = { (const Buffer_0000000140E88200*)pSrc->pData, pSrc->nCount };
    AssignAll(pThis, tSource);
    return pThis;
}
