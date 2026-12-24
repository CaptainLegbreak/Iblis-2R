extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

inline unsigned long long fmix64(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}

// fmix64 for a value below 2^33, where the first xor-shift does nothing.
inline unsigned long long Mix64(unsigned long long k)
{
    k *= 0xff51afd7ed558ccdull;
    k ^= k >> 33;
    k *= 0xc4ceb9fe1a85ec53ull;
    k ^= k >> 33;
    return k;
}

inline void HashCombine(unsigned long long& nSeed, unsigned long long nHash)
{
    nSeed ^= (nHash + (nSeed << 6)) + ((nSeed >> 2) + (long long)(int)0x9e3779b9);
}

struct Link_140AEF4D0
{
    Link_140AEF4D0* pNext;                  // 0x00
    Link_140AEF4D0* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }

    void Remove()
    {
        Unlink();
        pPrev = this;
        pNext = this;
    }

    void InsertBefore(Link_140AEF4D0* pWhere)
    {
        Unlink();
        pPrev = pWhere->pPrev;
        pNext = pWhere;
        pWhere->pPrev = this;
        pPrev->pNext = this;
    }
};

// A cached, reference-counted value on the cache's use list.
struct Value_140AEF4D0
{
    char pad00[0x8];
    long nRefs;                             // 0x08
    char pad0C[0x34];
    Link_140AEF4D0 tLink;                   // 0x40
};

struct Entry_140AEF4D0
{
    unsigned long long nKey;                // 0x00
    bool bFlag;                             // 0x08
    Value_140AEF4D0* pValue;                // 0x10
};

struct ValueRef_140AEF4D0
{
    Value_140AEF4D0* pValue;
};

struct Cache_140AEF4D0
{
    char pad00[0x10];
    Link_140AEF4D0 tUsed;                   // 0x10
    unsigned int* pBuckets;                          // 0x20
    Entry_140AEF4D0* pEntries;              // 0x28
    unsigned int* pNextIndex;                        // 0x30
    char pad38[0x8];
    unsigned int nBuckets;                  // 0x40

    ValueRef_140AEF4D0 sub_0000000140AEF4D0(unsigned long long nKey, bool bFlag);
};

// Looks up (nKey, bFlag); a hit moves its value to the front of the use list and returns a counted reference,
// a miss returns none.
// 0x0000000140AEF4D0
ValueRef_140AEF4D0 Cache_140AEF4D0::sub_0000000140AEF4D0(unsigned long long nKey, bool bFlag)
{
    ValueRef_140AEF4D0 tRef;
    unsigned long long nHash = fmix64(nKey);
    HashCombine(nHash, Mix64(bFlag));
    Entry_140AEF4D0* pEntry = nullptr;
    unsigned int nIndex = 0xFFFFFFFF;
    if (pBuckets)
    {
        for (nIndex = pBuckets[(unsigned int)nHash & (nBuckets - 1)]; nIndex != 0xFFFFFFFF; nIndex = pNextIndex[nIndex])
        {
            pEntry = &pEntries[nIndex];
            if (pEntry->nKey == nKey && pEntry->bFlag == bFlag)
                break;
        }
    }
    if (nIndex == 0xFFFFFFFF || !pEntry)
    {
        tRef.pValue = nullptr;
        return tRef;
    }
    Value_140AEF4D0* pFront = tUsed.pNext == &tUsed ? nullptr : (Value_140AEF4D0*)((char*)tUsed.pNext - 0x40);
    if (pEntry->pValue != pFront)
    {
        pEntry->pValue->tLink.Remove();
        pEntry->pValue->tLink.InsertBefore(tUsed.pNext);
    }
    tRef.pValue = pEntry->pValue;
    if (tRef.pValue)
        _InterlockedExchangeAdd(&tRef.pValue->nRefs, 1);
    return tRef;
}
