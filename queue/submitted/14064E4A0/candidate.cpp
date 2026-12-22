extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: a capacity with its top bit set marks the string's own inline buffer, otherwise the data is
// on the heap.
struct String_14064E4A0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_14064E4A0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct RefCount_14064E4A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct WeakRef_14064E4A0
{
    RefCount_14064E4A0* pRep;

    ~WeakRef_14064E4A0() { RefCount_14064E4A0* p = pRep; if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); }
};
struct HashNode_14064E4A0 {
    HashNode_14064E4A0* pNext;    // 0x00
    String_14064E4A0 tKey;        // 0x08
    char unk0x20[0xC8 - 0x20];
    WeakRef_14064E4A0 tWeak;      // 0xC8
};

struct HashTable_14064E4A0 {
    unsigned long long nBuckets;            // 0x00
    HashNode_14064E4A0** ppBuckets;   // 0x08
    unsigned long long nCount;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                struct { HashNode_14064E4A0* v; } pNodeHeld;   // non-original: a one-member struct decides the register
    pNodeHeld.v = ppBuckets[i];
                while (pNodeHeld.v)
                {
                    HashNode_14064E4A0* pNext = pNodeHeld.v->pNext;
                    pNodeHeld.v->tWeak.~WeakRef_14064E4A0();
                    pNodeHeld.v->tKey.~String_14064E4A0();
                    sub_0000000140BB4BD0()->Free(pNodeHeld.v);
                    pNodeHeld.v = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_14064E4A0 g_0000000141A865B8;   // 0x0000000141A865B8

// Empties a global string-keyed table: frees every node and its key, and clears the buckets (the bucket array stays).
// 0x000000014064E4A0
void sub_000000014064E4A0()
{
    g_0000000141A865B8.Clear();
}
