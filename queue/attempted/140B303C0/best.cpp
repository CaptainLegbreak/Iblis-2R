// Grows an array of 32-byte entries to hold at least nWanted: half again, at least 8; the entries move to the new
// storage (0x140B30690), the old ones release what they own through their own allocator, and the old storage goes
// back to the array's allocator.
struct IAllocator_140B303C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// An entry: a tagged allocator (low bit set: nothing to release) and the memory it owns.
struct Entry_140B303C0
{
    unsigned long long nAllocator;          // 0x00
    void* pMemory;                          // 0x08
    char pad10[0x10];

    ~Entry_140B303C0()
    {
        if (!(*(const unsigned char*)&nAllocator & 1))
            ((IAllocator_140B303C0*)(nAllocator & ~1ull))->Free(pMemory);
    }
};
Entry_140B303C0* sub_0000000140B30690(Entry_140B303C0* pDest, Entry_140B303C0* pFirst, unsigned int nCount);   // 0x0000000140B30690

struct EntryArray_140B303C0
{
    IAllocator_140B303C0* pAllocator;       // 0x00
    Entry_140B303C0* pData;                 // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    void Reserve(unsigned int nWanted);
    // New storage for nNew entries: the old ones move there, release what they own, and their storage is freed.
    Entry_140B303C0* Reallocate(Entry_140B303C0* pOld, unsigned int nOld, unsigned int nNew)
    {
        Entry_140B303C0* pNew = (Entry_140B303C0*)pAllocator->Allocate((unsigned long long)nNew * sizeof(Entry_140B303C0), 8);
        Entry_140B303C0* pMoved = sub_0000000140B30690(pNew, pOld, nOld);
        Entry_140B303C0* p = pData;
        if (unsigned int n0 = nCount)
        {
            for (unsigned long long n = n0; n; --n, ++p)
                p->~Entry_140B303C0();
        }
        pAllocator->Free(pData);
        return pMoved;
    }
};

// 0x0000000140B303C0
void EntryArray_140B303C0::Reserve(unsigned int nWanted)
{
    if (nWanted <= nCapacity)
        return;
    unsigned int nNew = nCapacity + (nCapacity >> 1);
    if (nWanted > nNew)
        nNew = nWanted;
    if (nNew < 8)
        nNew = 8;
    pData = Reallocate(pData, nCount, nNew);
    nCapacity = nNew;
}
