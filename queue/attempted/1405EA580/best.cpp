// Appends a pointer to a global array (ignoring null), growing the array by half when it is full.
struct IAllocator_1405EA580
{
    virtual ~IAllocator_1405EA580();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlign);
    virtual int Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1405EA580* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1405EA580;

struct PointerArray_1405EA580
{
    Entry_1405EA580** pData;            // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bNotOwned : 1;

    inline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nHalf = nCapacity >> 1;
            unsigned long long nNew = nCapacity + (nHalf + nCapacity >= nRequired ? nHalf : nRequired - nCapacity);
            nCapacity = nNew;
            IAllocator_1405EA580* pAllocator = sub_0000000140BB4BD0();
            Entry_1405EA580** pNew = static_cast<Entry_1405EA580**>(pAllocator->Allocate(nNew * sizeof(Entry_1405EA580*), alignof(void*) * 2));
            Entry_1405EA580** pDest = pNew;
            for (Entry_1405EA580** pSrc = pData, **pEnd = pData + nCount; pSrc != pEnd; ++pSrc, ++pDest)
                *pDest = *pSrc;
            if (!bNotOwned)
            {
                Entry_1405EA580** pOld = pData;
                IAllocator_1405EA580* pFreeAllocator = sub_0000000140BB4BD0();
                pFreeAllocator->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }

    __forceinline void PushBack(Entry_1405EA580* const& pValue)
    {
        unsigned long long nIndex = &pValue - pData;
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        Entry_1405EA580** pSlot = pData + nCount;
        if (nIndex < nCount)
            *pSlot = pData[nIndex];
        else
            *pSlot = pValue;
        ++nCount;
    }
};

extern PointerArray_1405EA580 g_0000000141A455F0;   // 0x0000000141A455F0

// 0x00000001405EA580
void sub_00000001405EA580(Entry_1405EA580* pEntry)
{
    if (pEntry)
        g_0000000141A455F0.PushBack(pEntry);
}
