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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// blz::string: a capacity with its top bit set marks the string's own inline buffer, otherwise the data is
// on the heap.
struct String_1405DEB80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    ~String_1405DEB80()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct RefCount_1405DEB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct WeakRef_1405DEB80
{
    RefCount_1405DEB80* pRep;

    ~WeakRef_1405DEB80() { RefCount_1405DEB80* p = pRep; if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); }
};
struct HashNode_1405DEB80 {
    HashNode_1405DEB80* pNext;    // 0x00
    String_1405DEB80 tKey;        // 0x08
    char unk0x20[0xC8 - 0x20];
    WeakRef_1405DEB80 tWeak;      // 0xC8
};

struct HashTable_1405DEB80 {
    unsigned long long nBuckets;            // 0x00
    HashNode_1405DEB80** ppBuckets;   // 0x08
    unsigned long long nCount;              // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                struct { HashNode_1405DEB80* v; } pNodeHeld;   // non-original: a one-member struct decides the register
    pNodeHeld.v = ppBuckets[i];
                while (pNodeHeld.v)
                {
                    HashNode_1405DEB80* pNext = pNodeHeld.v->pNext;
                    pNodeHeld.v->tWeak.~WeakRef_1405DEB80();
                    pNodeHeld.v->tKey.~String_1405DEB80();
                    sub_0000000140B3AC60()->Free(pNodeHeld.v);
                    pNodeHeld.v = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nCount = 0;
    }
};

extern HashTable_1405DEB80 g_00000001419973E0;   // 0x00000001419973E0

// Empties a global string-keyed table: frees every node and its key, and clears the buckets (the bucket array stays).
// 0x00000001405DEB80
void sub_00000001405DEB80()
{
    g_00000001419973E0.Clear();
}
