#include <intrin.h>
struct RefCount_14051CDF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct Shared_14051CDF0
{
    void* pObject;                          // 0x00
    RefCount_14051CDF0* pRefCount;                 // 0x08
    __forceinline Shared_14051CDF0(const Shared_14051CDF0& t) : pObject(t.pObject), pRefCount(t.pRefCount) { if (pRefCount) pRefCount->AddRefIfUsed(); }
    __forceinline ~Shared_14051CDF0() { if (pRefCount) pRefCount->Release(); }
};
struct Pair_14051CDF0
{
    unsigned int nKey;                      // 0x00
    Shared_14051CDF0 tValue;                       // 0x08
};
struct Node_14051CDF0
{
    Node_14051CDF0* pNext;                         // 0x00
    Pair_14051CDF0 tPair;                          // 0x08
};
struct Iterator_14051CDF0
{
    Node_14051CDF0* pNode;                         // 0x00
    Node_14051CDF0** ppBucket;                     // 0x08
    Node_14051CDF0** ppEnd;                        // 0x10

    __forceinline void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            ++ppBucket;
            while (ppBucket < ppEnd)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
                ++ppBucket;
            }
        }
    }
};
struct IntArray_00000001402206E0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
__declspec(noalias) void* sub_00000001400D6190(IntArray_00000001402206E0* pArray, unsigned long long nMinimum);   // 0x00000001400D6190
// iblis: differs the array of ints seen as the grow helper's array
__declspec(noalias) void sub_00000001402206E0(IntArray_00000001402206E0* pArray, int* pDest);   // 0x00000001402206E0
struct BackInserter_14051CDF0
{
    IntArray_00000001402206E0* pArray;
    __forceinline void Push(const int& nValue)
    {
        const long long nIndex = &nValue - pArray->pData;
        if (pArray->nCount == pArray->nCapacity)
        {
            const unsigned long long nMinimum = pArray->nCapacity + 1;
            if (nMinimum > pArray->nCapacity)
            {
                int* pNew = static_cast<int*>(sub_00000001400D6190(pArray, nMinimum));
                sub_00000001402206E0(pArray, pNew);
                pArray->bNotOwned = 0;
                pArray->pData = pNew;
            }
        }
        const int n = static_cast<unsigned long long>(nIndex) < pArray->nCount ? pArray->pData[nIndex] : nValue;
        pArray->pData[pArray->nCount] = n;
        ++pArray->nCount;
    }
};
struct GetKey_14051CDF0
{
    __forceinline int operator()(Pair_14051CDF0 t) const { return t.nKey; }
};

// The keys of a part of a map, added to an array: std::transform into a back inserter.
// 0x000000014051CDF0
BackInserter_14051CDF0* sub_000000014051CDF0(BackInserter_14051CDF0* pResult, Iterator_14051CDF0& tFirst, const Iterator_14051CDF0& tLast, BackInserter_14051CDF0 tOut, GetKey_14051CDF0 tGetKey)
{
    Node_14051CDF0* const pLast = tLast.pNode;
    for (; tFirst.pNode != pLast; tFirst.Next())
        tOut.Push(tGetKey(tFirst.pNode->tPair));
    pResult->pArray = tOut.pArray; return pResult;
}
