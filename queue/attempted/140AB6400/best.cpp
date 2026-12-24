// Grows an array of 32-byte entries to hold at least nWanted: half again, at least 8; the entries move to the new
// storage (0x140AB66D0), the old ones release what they own through their own allocator, and the old storage goes
// back to the array's allocator.
struct IAllocator_140AB6400
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// An entry: a tagged allocator (low bit set: nothing to release) and the memory it owns.
struct Entry_140AB6400
{
    unsigned long long nAllocator;          // 0x00
    void* pMemory;                          // 0x08
    char pad10[0x10];

    ~Entry_140AB6400()
    {
        if (!(*(const unsigned char*)&nAllocator & 1))
            ((IAllocator_140AB6400*)(nAllocator & ~1ull))->Free(pMemory);
    }
};
Entry_140AB6400* sub_0000000140AB66D0(Entry_140AB6400* pDest, Entry_140AB6400* pFirst, unsigned int nCount);   // 0x0000000140AB66D0

struct EntryArray_140AB6400
{
    IAllocator_140AB6400* pAllocator;       // 0x00
    Entry_140AB6400* pData;                 // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    void Reserve(unsigned int nWanted);
    // New storage for nNew entries: the old ones move there, release what they own, and their storage is freed.
    Entry_140AB6400* Reallocate(Entry_140AB6400* pOld, unsigned int nOld, unsigned int nNew)
    {
        Entry_140AB6400* pNew = (Entry_140AB6400*)pAllocator->Allocate((unsigned long long)nNew * sizeof(Entry_140AB6400), 8);
        Entry_140AB6400* pMoved = sub_0000000140AB66D0(pNew, pOld, nOld);
        Entry_140AB6400* p = pData;
        if (unsigned int n0 = nCount)
        {
            for (unsigned long long n = n0; n; --n, ++p)
                p->~Entry_140AB6400();
        }
        pAllocator->Free(pData);
        return pMoved;
    }
};

// 0x0000000140AB6400
void EntryArray_140AB6400::Reserve(unsigned int nWanted)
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
