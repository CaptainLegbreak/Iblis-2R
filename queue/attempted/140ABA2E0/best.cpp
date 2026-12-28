#include <intrin.h>

struct Object_140ABA2E0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08
    volatile long nRefs;                    // 0x08
};
struct Ref_140ABA2E0
{
    Object_140ABA2E0* pObject;

    __forceinline void Release()
    {
        Object_140ABA2E0* const p = pObject; if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};
__forceinline void Move(unsigned int& a, const unsigned int& b) { a = b; }
__forceinline void Relink(unsigned int* p, unsigned int nTo, unsigned int nFrom) { p[nTo] = p[nFrom]; }
struct Lookup_140ABA480
{
    unsigned int nIndex;                    // 0x00
    unsigned int* pLink;                    // 0x08
};
struct Entry_140ABA480
{
    unsigned long long nKey;                // 0x00
    Ref_140ABA2E0 tValue;                   // 0x08
};
inline unsigned long long Mix_140ABA480(unsigned long long h)
{
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ull;
    return (unsigned int)h ^ (h >> 33);
}
// A hash map whose entries lie side by side; the chains are indices, 0xFFFFFFFF ends one.
struct Map_140ABA480
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140ABA480* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    char unk18[8];
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    // 0x0000000140ABA480
    // Defined here as LTCG saw it: the caller knows that the result's address isn't kept.
    __declspec(noinline) Lookup_140ABA480 sub_0000000140ABA480(const unsigned long long& rKey)
    {
        unsigned long long nKey = rKey;
        unsigned int* pLink = &pBuckets[Mix_140ABA480(nKey) & (nBuckets - 1)];
        unsigned int nIndex = *pLink;
        while (nIndex != 0xFFFFFFFF && pEntries[nIndex].nKey != nKey)
        {
            pLink = &pNext[nIndex];
            nIndex = *pLink;
        }
        return { nIndex, pLink };
    }
    __forceinline unsigned int* FindLink(const unsigned long long& rKey)
    {
        const unsigned long long nKey = rKey;
        unsigned int* pLink = &pBuckets[Mix_140ABA480(nKey) & (nBuckets - 1)];
        unsigned int nIndex = *pLink;
        while (nIndex != 0xFFFFFFFF && pEntries[nIndex].nKey != nKey)
        {
            pLink = &pNext[nIndex];
            nIndex = *pLink;
        }
        return pLink;
    }
    __forceinline void SetNext(unsigned int n, unsigned int nValue) { pNext[n] = nValue; }
    __forceinline unsigned int GetNext(unsigned int n) const { return pNext[n]; }
    bool Erase(const unsigned long long& rKey);
};
// Takes the entry with a key out of the map: the last entry moves into its place.
// 0x0000000140ABA2E0
bool Map_140ABA480::Erase(const unsigned long long& rKey)
{
    if (!pBuckets)
        return false;
    const Lookup_140ABA480 tFound = sub_0000000140ABA480(rKey);
    const unsigned int nIndex = tFound.nIndex;
    if (nIndex == 0xFFFFFFFF)
        return false;
    *tFound.pLink = pNext[nIndex];
    --nCount;
    Entry_140ABA480& tEntry = pEntries[nIndex];
    if (nIndex == nCount)
    {
        tEntry.tValue.Release();
    }
    else
    {
    Entry_140ABA480& tLast = pEntries[nCount];
    unsigned int* const pLastLink = FindLink(tLast.nKey);
    tEntry.tValue.Release();
    tEntry.nKey = tLast.nKey;
    tEntry.tValue.pObject = tLast.tValue.pObject;
    tLast.tValue.pObject = nullptr;
    *pLastLink = nIndex;
    *(pNext + nIndex) = pNext[nCount];
    }
    return true;
}
