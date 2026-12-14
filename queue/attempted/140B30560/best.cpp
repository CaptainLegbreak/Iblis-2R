extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_140B30560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B30560
{
    char aData[0x20];
};

struct List_0000000140B30560
{
    IAllocator_140B30560* pOwner;                // 0x00
    Entry_140B30560* pData;                      // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    void Init(unsigned int nCount);
};

// Grows the storage to hold at least nCount entries (by half again, at least 8), keeping the entries.
// 0x0000000140B30560
void List_0000000140B30560::Init(unsigned int nCount)
{
    if (nCount > nCapacity)
    {
        unsigned int nNewCapacity = nCapacity + (nCapacity >> 1);
        if (nCount > nNewCapacity)
            nNewCapacity = nCount;
        if (nNewCapacity < 8)
            nNewCapacity = 8;
        Entry_140B30560* pNew = static_cast<Entry_140B30560*>(pOwner->Allocate(static_cast<unsigned long long>(nNewCapacity) * sizeof(Entry_140B30560), 8));
        if (nSize)
            memcpy(pNew, pData, static_cast<unsigned long long>(nSize) * sizeof(Entry_140B30560));
        pOwner->Free(pData);
        pData = pNew;
        nCapacity = nNewCapacity;
    }
}
