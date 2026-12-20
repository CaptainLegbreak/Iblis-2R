// Clears a hash map: marks every bucket empty, unlinks each entry from its list and drops the entry's reference to its
// value object, then sets the entry count to zero.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140B2FC70
{
    virtual void Unknown0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

struct ListNode_140B2FC70
{
    ListNode_140B2FC70* pNext;              // 0x00
    ListNode_140B2FC70* pPrev;              // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Entry_140B2FC70
{
    char unk0x00[0x10];
    RefCounted_140B2FC70* pValue;           // 0x10
    ListNode_140B2FC70 tNode;               // 0x18
};

struct HashMap_140B2FC70
{
    int* pBuckets;                          // 0x00
    Entry_140B2FC70* pEntries;              // 0x08
    char unk0x10[0x20 - 0x10];
    unsigned int nBucketCount;              // 0x20
    unsigned int nEntryCount;               // 0x24

    void Clear();
};

// 0x0000000140B2FC70
void HashMap_140B2FC70::Clear()
{
    if (pBuckets)
    {
        for (unsigned int i = 0; i < nBucketCount; ++i)
            pBuckets[i] = -1;
    }
    for (unsigned int i = 0; i < nEntryCount; ++i)
    {
        Entry_140B2FC70* pEntry = &pEntries[i];
        pEntry->tNode.Unlink();
        RefCounted_140B2FC70* pValue = pEntry->pValue;
        if (pValue && _InterlockedExchangeAdd(&pValue->nRefs, -1) == 1)
            pValue->Destroy();
    }
    nEntryCount = 0;
}
