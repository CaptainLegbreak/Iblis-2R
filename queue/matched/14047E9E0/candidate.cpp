struct Object_14047ED70
{
    char unk0x00[0x10];
    char szName[0x130 - 0x10]; // 0x10
    unsigned long long nKey;   // 0x130
};

// non-original: strcmp's comparison loop
inline int StrCmp_14047ED70(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    int nRight = (unsigned char)*szRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft - nRight;
}

struct Order_14047ED70
{
    bool operator()(const Object_14047ED70* const& pLeft, const Object_14047ED70* const& pRight) const
    {
        if (pLeft->nKey != pRight->nKey)
            return pLeft->nKey >= pRight->nKey;
        return StrCmp_14047ED70(pLeft->szName, pRight->szName) < 0;
    }
};

typedef Object_14047ED70* Item;
Item* sub_000000014047ED70(Item* pFirst1, Item* pLast1, Item* pFirst2, Item* pLast2, Item* pResult);   // 0x000000014047ED70
// iblis: differs the merge never reads its comparison object, and link-time code generation dropped that argument at every call

inline void InsertionSort(Item* pFirst, Item* pLast, Order_14047ED70 tLess)
{
    if (pLast - pFirst > 1)
    {
        for (Item* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            const Item pValue = *pNext;
            Item* pHole = pNext;
            while (pHole != pFirst && tLess(pValue, pHole[-1]))
            {
                *pHole = pHole[-1];
                --pHole;
            }
            *pHole = pValue;
        }
    }
}

// Sorts with a buffer of the same length: halves are sorted by quarters, each half is merged into the buffer and the two of them
// back into place. The same key comes in the order of the names. 32 entries or fewer get an insertion sort.
// 0x000000014047E9E0
void sub_000000014047E9E0(Item* pFirst, Item* pLast, Item* pBuffer, Order_14047ED70 tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount <= 32)
    {
        InsertionSort(pFirst, pLast, tLess);
        return;
    }
    const long long nMiddle = nCount / 2;
    Item* const pHalf = pFirst + nMiddle;
    if (nMiddle > 1)
    {
        const long long nQuarter = nMiddle / 2;
        Item* const pPart = pFirst + nQuarter;
        sub_000000014047E9E0(pFirst, pPart, pBuffer, tLess);
        sub_000000014047E9E0(pPart, pHalf, pBuffer + nQuarter, tLess);
        sub_000000014047ED70(pFirst, pPart, pPart, pHalf, pBuffer);
    }
    else
    {
        *pBuffer = *pFirst;
    }
    if (pLast - pHalf > 1)
    {
        const long long nQuarter = ((pLast - pHalf) + nCount) / 2;
        Item* const pPart = pFirst + nQuarter;
        sub_000000014047E9E0(pHalf, pPart, pBuffer + nMiddle, tLess);
        sub_000000014047E9E0(pPart, pLast, pBuffer + nQuarter, tLess);
        sub_000000014047ED70(pHalf, pPart, pPart, pLast, pBuffer + nMiddle);
    }
    else
    {
        pBuffer[nMiddle] = *pHalf;
    }
    sub_000000014047ED70(pBuffer, pBuffer + nMiddle, pBuffer + nMiddle, pBuffer + nCount, pFirst);
}
