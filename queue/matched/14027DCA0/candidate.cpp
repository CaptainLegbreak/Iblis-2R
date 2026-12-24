struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_14027DCA0
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};

struct Entry_140078610 { char data[0xD0]; };
void sub_0000000140078610(Entry_140078610* pBegin, Entry_140078610* pEnd);   // 0x0000000140078610
Entry_140078610* sub_000000014027E7E0(const Entry_140078610* pFirst, const Entry_140078610* pLast, Entry_140078610* pDest);   // 0x000000014027E7E0
Entry_140078610* sub_000000014027E8A0(const Entry_140078610* pFirst, const Entry_140078610* pLast, Entry_140078610* pDest);   // 0x000000014027E8A0

// A vector of 0xE0-byte entries; the capacity's top bit marks storage it does not own.
struct Vector_14027DCA0
{
    Entry_140078610* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    Vector_14027DCA0& operator=(const Vector_14027DCA0& tOther);
};

// 0x000000014027DCA0
Vector_14027DCA0& Vector_14027DCA0::operator=(const Vector_14027DCA0& tOther)
{
    if (this == &tOther)
        return *this;
    if (tOther.nSize <= nSize)
    {
        Entry_140078610* pEnd = sub_000000014027E7E0(tOther.pData, tOther.pData + tOther.nSize, pData);
        sub_0000000140078610(pEnd, pData + nSize);
        nSize = tOther.nSize;
        return *this;
    }
    if (tOther.nSize <= (nCapacity & 0x7FFFFFFFFFFFFFFFll))
    {
        Entry_140078610* pMid = sub_000000014027E7E0(tOther.pData, tOther.pData + nSize, pData);
        sub_000000014027E8A0(tOther.pData + nSize, tOther.pData + tOther.nSize, pMid);
        nSize = tOther.nSize;
        return *this;
    }
    sub_0000000140078610(pData, pData + nSize);
    if (nCapacity >= 0)
    {
        void* pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
        pData = nullptr;
    }
    unsigned long long nCount = tOther.nSize;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pfnAllocate = (*(AllocatorVtbl_14027DCA0**)pAllocator)->pfnAllocate;
    Entry_140078610* pNew = (Entry_140078610*)pfnAllocate(pAllocator, nCount * sizeof(Entry_140078610), 0x10);
    sub_000000014027E8A0(tOther.pData, tOther.pData + tOther.nSize, pNew);
    nSize = tOther.nSize;
    nCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFll;
    pData = pNew;
    return *this;
}
