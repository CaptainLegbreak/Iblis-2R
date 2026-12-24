// Finds a model's entry by the hash of its path and hands it out with a user added, or none.
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_14083F070
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
};
struct EntryRef_140840450
{
    Object_14083F070* p;                    // 0x00

    __forceinline EntryRef_140840450(Object_14083F070* pObject) : p(pObject)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers, 1);
    }
    __forceinline EntryRef_140840450(const EntryRef_140840450& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers, 1);
    }
    __forceinline ~EntryRef_140840450() {}
};
struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct Node_140842A40
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Object_14083F070* pValue;               // 0x10
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct BlzHashTable : UIntHashTable_14008B260
{
    void*& sub_0000000140842A40(const unsigned int& nKey);
};
extern BlzHashTable g_0000000141D0B5A0;   // 0x0000000141D0B5A0
extern void* g_0000000141DEA298;   // 0x0000000141DEA298

__forceinline Object_14083F070** FindSlot(UIntHashTable_14008B260* pMap, unsigned int nKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14008B260** ppSlot = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    return *ppSlot ? &reinterpret_cast<Node_140842A40*>(*ppSlot)->pValue : nullptr;
}

// 0x0000000140840450
EntryRef_140840450 sub_0000000140840450(unsigned int nHash)
{
    struct Guard { __forceinline Guard() { AcquireSRWLockExclusive(&g_0000000141DEA298); } __forceinline ~Guard() { ReleaseSRWLockExclusive(&g_0000000141DEA298); } } tGuard;
    Object_14083F070** ppValue = FindSlot(&g_0000000141D0B5A0, nHash);
    if (ppValue)
        return EntryRef_140840450(*ppValue);
    return EntryRef_140840450(nullptr);
}
