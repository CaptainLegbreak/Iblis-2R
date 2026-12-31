extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocFn_140817750)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
// The original reads the allocator's slot into a register before the call.
inline void* Allocate(unsigned long long nSize)
{
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocFn_140817750 pfnAlloc = reinterpret_cast<AllocFn_140817750>((*reinterpret_cast<void***>(pAllocator))[1]);
    return pfnAlloc(pAllocator, nSize, 16);
}

// A growing array of bytes.
struct Bytes_140817750
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static void Fill(unsigned char* p, unsigned char* pEnd, const unsigned char& nValue)
    {
        const long long nCount = pEnd - p;
        if (nCount > 0)
            memset(p, nValue, nCount);
    }
    static __forceinline void Construct(unsigned char* p, unsigned char* pEnd, const unsigned char& nValue)
    {
        for (; p != pEnd; ++p)
            *p = nValue;
    }
    unsigned char* End() { return pData + nSize; }
    void Erase(unsigned char* pFirst, unsigned char* pLast)
    {
        if (pFirst != pLast)
        {
            const unsigned long long nTail = End() - pLast;
            memmove(pFirst, pLast, nTail);
            nSize = pFirst + nTail - pData;
        }
    }
    void Assign(unsigned long long nCount, const unsigned char& nValue);
};

// Makes the array hold nCount copies of a value.
// 0x0000000140817750
void Bytes_140817750::Assign(unsigned long long nCount, const unsigned char& nValue)
{
    if (nCount <= nSize)
    {
        Fill(pData, pData + nCount, nValue);
        Erase(pData + nCount, End());
        return;
    }
    if (nCount <= nCapacity)
    {
        Fill(pData, End(), nValue);
        Construct(End(), pData + nCount, nValue);
    }
    else
    {
            if (!bNotOwned)
            {
                void* const pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
                pData = nullptr;
            }
            pData = static_cast<unsigned char*>(Allocate(nCount));
            nCapacity = nCount;
            bNotOwned = 0;
            Construct(pData, pData + nCount, nValue);
    }
    nSize = nCount;
}
