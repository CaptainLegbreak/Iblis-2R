// 0x0000000140B33D10  grows the entry and chain arrays of a chained hash table to the given capacity (at least 8),
// building the bucket array first when the table has none.

struct Allocator_B33C30 { virtual void Slot0(); virtual void* Alloc(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct Entry_B33C30 { unsigned int key; char rest[12]; };
struct Table_B33C30
{
    unsigned int* buckets;          // 0x00
    Entry_B33C30* entries;          // 0x08
    unsigned int* next;             // 0x10
    Allocator_B33C30* allocator;    // 0x18
    unsigned int capacity;          // 0x20
    unsigned int count;             // 0x24
    unsigned int entryCapacity;     // 0x28
};

void sub_0000000140B33C30(Table_B33C30* p, unsigned int required);   // 0x0000000140B33C30

// 0x0000000140B33D10
void sub_0000000140B33D10(Table_B33C30* p, unsigned int required)
{
    if (!p->buckets)
        sub_0000000140B33C30(p, p->capacity);
    unsigned long long nCapacity = required >= 8 ? required : 8;
    Entry_B33C30* pEntries = (Entry_B33C30*)p->allocator->Alloc((unsigned long long)nCapacity * sizeof(Entry_B33C30), 16);
    unsigned int* pNext = (unsigned int*)p->allocator->Alloc((unsigned long long)nCapacity * sizeof(unsigned int), 16);
    for (unsigned int i = 0; i < p->count; ++i)
    {
        pEntries[i] = p->entries[i];
        pNext[i] = p->next[i];
    }
    p->allocator->Free(p->entries);
    p->allocator->Free(p->next);
    p->next = pNext;
    p->entries = pEntries;
    p->entryCapacity = nCapacity;
}
