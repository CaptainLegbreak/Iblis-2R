struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_1402C7070
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};

struct Entry_140087440 { char data[0xE0]; };
void sub_0000000140087440(Entry_140087440* pBegin, Entry_140087440* pEnd);   // 0x0000000140087440
Entry_140087440* sub_00000001402C7BF0(const Entry_140087440* pFirst, const Entry_140087440* pLast, Entry_140087440* pDest);   // 0x00000001402C7BF0
Entry_140087440* sub_00000001402C7CE0(const Entry_140087440* pFirst, const Entry_140087440* pLast, Entry_140087440* pDest);   // 0x00000001402C7CE0

// A vector of 0xE0-byte entries; the capacity's top bit marks storage it does not own.
struct Vector_1402C7070
{
    Entry_140087440* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    Vector_1402C7070& operator=(const Vector_1402C7070& tOther);
};

// 0x00000001402C7070
Vector_1402C7070& Vector_1402C7070::operator=(const Vector_1402C7070& tOther)
{
    if (this == &tOther)
        return *this;
    if (tOther.nSize <= nSize)
    {
        Entry_140087440* pEnd = sub_00000001402C7BF0(tOther.pData, tOther.pData + tOther.nSize, pData);
        sub_0000000140087440(pEnd, pData + nSize);
        nSize = tOther.nSize;
        return *this;
    }
    if (tOther.nSize <= (nCapacity & 0x7FFFFFFFFFFFFFFFll))
    {
        Entry_140087440* pMid = sub_00000001402C7BF0(tOther.pData, tOther.pData + nSize, pData);
        sub_00000001402C7CE0(tOther.pData + nSize, tOther.pData + tOther.nSize, pMid);
        nSize = tOther.nSize;
        return *this;
    }
    sub_0000000140087440(pData, pData + nSize);
    if (nCapacity >= 0)
    {
        void* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = nullptr;
    }
    unsigned long long nCount = tOther.nSize;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    auto pfnAllocate = (*(AllocatorVtbl_1402C7070**)pAllocator)->pfnAllocate;
    Entry_140087440* pNew = (Entry_140087440*)pfnAllocate(pAllocator, nCount * sizeof(Entry_140087440), 0x10);
    sub_00000001402C7CE0(tOther.pData, tOther.pData + tOther.nSize, pNew);
    nSize = tOther.nSize;
    nCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFll;
    pData = pNew;
    return *this;
}
