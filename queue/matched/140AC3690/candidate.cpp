// iblis: std:c++17
#include <new>
extern "C" int __cdecl memcmp(const void*, const void*, unsigned long long);
#pragma intrinsic(memcmp)
// 0x0000000140AC3690  chained hash map with a 16-byte key: emplace(key), default-constructing the value
struct Allocator_B2FFD0{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};

struct Key_140AC3690
{
    unsigned long long nLow;                // 0x00
    unsigned long long nHigh;               // 0x08

    bool operator==(const Key_140AC3690& tOther) const { return memcmp(this, &tOther, sizeof(*this)) == 0; }
};

struct Value_140AC3690
{
    unsigned long long aWords[2] = {};      // 0x00
    unsigned long long nCount;              // 0x10

    Value_140AC3690()
    {
        aWords[1] = 0;
        nCount = 0;
    }
};

struct Entry_140AC3690
{
    Key_140AC3690 tKey;                     // 0x00
    Value_140AC3690 tValue;                 // 0x10
};

struct Table_B2FFD0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140AC3690* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_B2FFD0* pAllocator;           // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nEntryCapacity;            // 0x28
};
void sub_0000000140AB5D70(Table_B2FFD0* p, unsigned int required);   // 0x0000000140AB5D70
void sub_0000000140AC39D0(Table_B2FFD0* p, unsigned int nCapacity);   // 0x0000000140AC39D0

struct EmplaceResult_140AC3690
{
    Entry_140AC3690* pEntry;                // 0x00
    bool bInserted;                         // 0x08
};

struct Map_140AC3690 : Table_B2FFD0
{
    EmplaceResult_140AC3690 Emplace(const Key_140AC3690& tKey);
};

// 0x0000000140AC3690
EmplaceResult_140AC3690 Map_140AC3690::Emplace(const Key_140AC3690& tKey)
{
    Table_B2FFD0* pTable = this;
    unsigned int nBucket = (pTable->nBucketCount - 1) & *(const unsigned int*)&tKey;
    if (pTable->pBuckets)
    {
        for (unsigned int i = pTable->pBuckets[nBucket]; i != ~0u; )
        {
            const unsigned long long n = i;
            Entry_140AC3690* pEntry = &pTable->pEntries[n];
            if (pEntry->tKey == tKey)
                return { pEntry, false };
            i = pTable->pNext[n];
        }
    }
    unsigned int nIndex = pTable->nCount;
    if (nIndex == pTable->nEntryCapacity)
        sub_0000000140AC39D0(pTable, pTable->nEntryCapacity * 2);
    pTable->pNext[nIndex] = pTable->pBuckets[nBucket];
    pTable->pBuckets[nBucket] = nIndex;
    ++pTable->nCount;
    Entry_140AC3690* pEntry = &pTable->pEntries[nIndex];
    new (pEntry) Entry_140AC3690{ tKey, Value_140AC3690() };
    if (pTable->nCount > pTable->nBucketCount)
        sub_0000000140AB5D70(pTable, pTable->nBucketCount * 2);
    return { pEntry, true };
}
