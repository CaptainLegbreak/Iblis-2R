// Resizes an array of 16-byte entries: shrinking erases the tail, growing reserves room (capacity + 10 at least)
// and leaves the new entries as they are. False when the allocation fails.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_140952770
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_140952770* g_0000000141E36910;   // 0x0000000141E36910

struct Entry_140952770
{
    unsigned long long a;
    unsigned long long b;
};

struct Array_140952770
{
    Entry_140952770* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Erase(Entry_140952770* pFirst, Entry_140952770* pLast)
    {
        if (pFirst == pLast)
            return;
        Entry_140952770* pEnd = pData + nCount;
        long long nMove = pEnd - pLast;
        memcpy(pFirst, pLast, nMove * sizeof(Entry_140952770));
        nCount = (pFirst + nMove) - pData;
    }

    __forceinline bool Reserve(unsigned long long nWanted)
    {
        if (nWanted <= nCapacity)
            return true;
        unsigned long long nNew = nCapacity + 10;
        if (nNew < nWanted)
            nNew = nWanted;
        unsigned long long nBytes = nNew * sizeof(Entry_140952770);
        if (!nBytes)
            return false;
        Entry_140952770* pNew = (Entry_140952770*)g_0000000141E36910->Alloc(nBytes, 4);
        if (!pNew)
            return false;
        nCapacity = nNew;
        Entry_140952770* pDest = pNew;
        for (Entry_140952770* p = pData; p != pData + nCount; ++p, ++pDest)
            *pDest = *p;
        if (!bNotOwned)
            g_0000000141E36910->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        return true;
    }

    bool Resize(unsigned long long nNewCount);
};

// 0x0000000140952770
bool Array_140952770::Resize(unsigned long long nNewCount)
{
    if (nNewCount == nCount)
        return true;
    if (nNewCount < nCount)
    {
        Erase(pData + nNewCount, pData + nCount);
        return true;
    }
    if (nNewCount > nCount)
    {
        if (!Reserve(nNewCount))
            return false;
        nCount = nNewCount;
        return true;
    }
    return false;
}
