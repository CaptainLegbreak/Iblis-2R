// Finds a model's entry by the hash of its path and hands it out with a user added, or none.
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_1407CDF10
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
};
struct EntryRef_1407CF2F0
{
    Object_1407CDF10* p;                    // 0x00

    __forceinline EntryRef_1407CF2F0(Object_1407CDF10* pObject) : p(pObject)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers, 1);
    }
    __forceinline EntryRef_1407CF2F0(const EntryRef_1407CF2F0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers, 1);
    }
    __forceinline ~EntryRef_1407CF2F0() {}
};
struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct Node_1407D18D0
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Object_1407CDF10* pValue;               // 0x10
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct BlzHashTable : UIntHashTable_14007C1C0
{
    void*& sub_00000001407D18D0(const unsigned int& nKey);
};
extern BlzHashTable g_0000000141C1C3D0;   // 0x0000000141C1C3D0
extern void* g_0000000141CFB090;   // 0x0000000141CFB090

__forceinline Object_1407CDF10** FindSlot(UIntHashTable_14007C1C0* pMap, unsigned int nKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14007C1C0** ppSlot = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    return *ppSlot ? &reinterpret_cast<Node_1407D18D0*>(*ppSlot)->pValue : nullptr;
}

// 0x00000001407CF2F0
EntryRef_1407CF2F0 sub_00000001407CF2F0(unsigned int nHash)
{
    struct Guard { __forceinline Guard() { AcquireSRWLockExclusive(&g_0000000141CFB090); } __forceinline ~Guard() { ReleaseSRWLockExclusive(&g_0000000141CFB090); } } tGuard;
    Object_1407CDF10** ppValue = FindSlot(&g_0000000141C1C3D0, nHash);
    if (ppValue)
        return EntryRef_1407CF2F0(*ppValue);
    return EntryRef_1407CF2F0(nullptr);
}
