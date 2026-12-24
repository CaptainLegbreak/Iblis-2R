using U64 = unsigned long long;
struct Allocator_140AB4460 { virtual void Slot0(); virtual void* Alloc(U64, U64); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };

// A trivially copied 16-byte value.
struct Value_140AE60F0
{
    U64 nFirst;
    U64 nSecond;
};

struct Entry_140AB4460;
struct Index_140AB4460
{
    unsigned* pBuckets;                     // 0x00
    Value_140AE60F0* pEntries;              // 0x08
    unsigned* pNext;                        // 0x10
    Allocator_140AB4460* pAllocator;        // 0x18
    unsigned nBuckets;                      // 0x20
    unsigned nCount;                        // 0x24
    unsigned nCapacity;                     // 0x28
};
void sub_0000000140AB4460(Index_140AB4460*, unsigned);   // 0x0000000140AB4460

// Adds an entry at the head of a bucket's chain, growing the entry and chain arrays (doubling, at least 8) when full;
// returns the new entry. Same as 0x140AB4300 for a trivially copied value.
// 0x0000000140AE60F0
Value_140AE60F0* sub_0000000140AE60F0(Index_140AB4460* self, unsigned bucket)
{
    unsigned old = self->nCount;
    if (old == self->nCapacity)
    {
        unsigned capacity = self->nCapacity * 2;
        if (!self->pBuckets)
            sub_0000000140AB4460(self, self->nBuckets);
        if (capacity < 8)
            capacity = 8;
        auto entries = static_cast<Value_140AE60F0*>(self->pAllocator->Alloc(U64(capacity) * 16, 16));
        // the second allocation reads the allocator's slot into a register first
        typedef void* (*AllocFn)(Allocator_140AB4460*, U64, U64);
        AllocFn pfnAlloc = (*reinterpret_cast<AllocFn* const*>(self->pAllocator))[1];
        auto next = static_cast<unsigned*>(pfnAlloc(self->pAllocator, U64(capacity) * 4, 16));
        for (unsigned i = 0; i < self->nCount; ++i)
        {
            entries[i] = self->pEntries[i];
            next[i] = self->pNext[i];
        }
        self->pAllocator->Free(self->pEntries);
        self->pAllocator->Free(self->pNext);
        self->pEntries = entries;
        self->nCapacity = capacity;
        self->pNext = next;
    }
    self->pNext[old] = self->pBuckets[bucket];
    self->pBuckets[bucket] = old;
    ++self->nCount;
    return self->pEntries + old;
}
