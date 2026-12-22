struct Allocator_B33C30;
typedef void* (*AllocFn_140B6CFA0)(Allocator_B33C30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140B6CFA0
{
    void* pfnSlot0;
    AllocFn_140B6CFA0 pfnAlloc;
};
struct Allocator_B33C30
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Entry_B33C30
{
    unsigned int key;
    char rest[12];
};
// A chained hash table: buckets, entries with their next links, and the allocator.
struct Table_B33C30
{
    unsigned int* buckets;                  // 0x00
    Entry_B33C30* entries;                  // 0x08
    unsigned int* next;                     // 0x10
    Allocator_B33C30* allocator;            // 0x18
    unsigned int capacity;                  // 0x20
    unsigned int count;                     // 0x24
    unsigned int entryCapacity;             // 0x28
};

void sub_0000000140B33C30(Table_B33C30* p, unsigned int required);   // 0x0000000140B33C30

// Grows the entry and link arrays to hold nRequired entries (at least 8), copying the ones in use.
// 0x0000000140B6CFA0
void sub_0000000140B6CFA0(Table_B33C30* p, unsigned int nRequired)
{
    if (!p->buckets)
        sub_0000000140B33C30(p, p->capacity);
    unsigned int nCapacity = nRequired >= 8 ? nRequired : 8;
    Entry_B33C30* pEntries = (Entry_B33C30*)p->allocator->Alloc((unsigned long long)nCapacity * sizeof(Entry_B33C30), 16);
    Allocator_B33C30* pAllocator = p->allocator;
    AllocFn_140B6CFA0 pfnAlloc = (*reinterpret_cast<AllocatorVtbl_140B6CFA0**>(pAllocator))->pfnAlloc;
    unsigned int* pNext = (unsigned int*)pfnAlloc(pAllocator, (unsigned long long)nCapacity * sizeof(unsigned int), 16);
    for (unsigned int i = 0; i < p->count; ++i)
    {
        pEntries[i] = p->entries[i];
        pNext[i] = p->next[i];
    }
    p->allocator->Free(p->entries);
    p->allocator->Free(p->next);
    p->entries = pEntries;
    p->next = pNext;
    p->entryCapacity = (nRequired >= 8 ? nRequired : 8);
}
