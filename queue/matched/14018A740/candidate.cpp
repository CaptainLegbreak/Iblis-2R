struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorSlots
{
    void* pfSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
// Reads the slot first, then calls it.
inline void* Allocate16(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}
struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                  // 0x00
    int nKey;                               // 0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzIntHashTable g_00000001419EB7E8;   // 0x00000001419EB7E8
void sub_000000014018B4D0(BlzIntHashTable* pUnused, unsigned long long nRequested);   // 0x000000014018B4D0
inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline BlzIntHashNode** FindLink(BlzIntHashNode** ppLink, int nKey)
{
    for (BlzIntHashNode* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
// Adds a number to the global set unless it is there. The table grows when it gets too full.
// 0x000000014018A740
void sub_000000014018A740(int nKey)
{
    if (!g_00000001419EB7E8.ppBuckets)
        sub_000000014018B4D0(nullptr, g_00000001419EB7E8.nBucketCount);
    BlzIntHashNode** ppLink = FindLink(&g_00000001419EB7E8.ppBuckets[HashKey(nKey) & (g_00000001419EB7E8.nBucketCount - 1)], nKey);
    if (*ppLink)
        return;
    BlzIntHashNode* pNode = (BlzIntHashNode*)Allocate16(sizeof(BlzIntHashNode));
    pNode->pNext = nullptr;
    pNode->nKey = nKey;
    *ppLink = pNode;
    ++g_00000001419EB7E8.nSize;
    if ((float)g_00000001419EB7E8.nSize / (float)g_00000001419EB7E8.nBucketCount > g_00000001419EB7E8.fMaxLoadFactor)
        sub_000000014018B4D0(nullptr, g_00000001419EB7E8.nBucketCount * 2);
}
