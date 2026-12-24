#include <cstring>

// A key in the owner's heap: the key bytes and what goes with them.
struct HeapEntry_140ADE460
{
    const void* pKey;           // 0x00
    void* pValue;               // 0x08
};

// The heap's owner: the length of every key is the byte at +0x4C.
struct HeapOwner_140ADE460
{
    char aUnknown00[0x4C];
    unsigned char nKeySize;     // 0x4C
};

// std::push_heap of // Moves value up from position nHole towards nTop while its parent compares after it (EASTL promote_heap).
template <typename T, typename Compare>
inline void PromoteHeap(T* pFirst, long long nTop, long long nHole, const T& value, Compare compare)
{
    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && compare(pFirst[nParent], value); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = value;
}

// The heap's ordering: keys compared over the owner's key length, smallest on top.
struct KeyGreater_140ADE460
{
    HeapOwner_140ADE460* pOwner;
    bool operator()(const HeapEntry_140ADE460& a, const HeapEntry_140ADE460& b) const
    {
        return memcmp(a.pKey, b.pKey, pOwner->nKeySize) > 0;
    }
};

// push_heap of the entry just appended at pLast - 1.
// 0x0000000140ADE460
void sub_0000000140ADE460(HeapEntry_140ADE460* pFirst, HeapEntry_140ADE460* pLast, KeyGreater_140ADE460 compare)
{
    if (pLast - pFirst >= 2)
    {
        --pLast;
        HeapEntry_140ADE460 tBottom = *pLast;
        PromoteHeap(pFirst, 0LL, (long long)(pLast - pFirst), tBottom, compare);
    }
}
