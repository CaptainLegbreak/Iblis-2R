// Sorts the array by key and drops entries whose key repeats the one before (std::sort, then std::unique and a resize).
#include <new>

struct Payload_1408C92C0
{
    int aWords[4];
};

struct Item_1408C92C0
{
    int nKey;                               // 0x00
    Payload_1408C92C0 tPayload;             // 0x04

    Item_1408C92C0() : nKey(0), tPayload() {}
    Item_1408C92C0(const Item_1408C92C0&) = default;
    Item_1408C92C0& operator=(const Item_1408C92C0& t) { nKey = t.nKey; tPayload = t.tPayload; return *this; }
};

struct Less
{
    bool operator()(const Item_1408C92C0& tLeft, const Item_1408C92C0& tRight) const { return tLeft.nKey < tRight.nKey; }
};

void sub_00000001408C37D0(Item_1408C92C0* pFirst, Item_1408C92C0* pLast, long long nDepth, Less tLess);   // 0x00000001408C37D0

struct Array_000000014088CAD0;
void sub_000000014088CA20(Array_000000014088CAD0* pThis, unsigned long long nRequired);   // 0x000000014088CA20

struct SortedArray_14088C5C0
{
    Item_1408C92C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)
    Less tLess;                             // 0x18

    Item_1408C92C0* begin() const { return pData; }
    Item_1408C92C0* end() const { return pData + nSize; }

    void Resize(unsigned long long nNewSize)
    {
        if (nNewSize < nSize)
        {
            Item_1408C92C0* pNewEnd = pData + nNewSize;
            if (pNewEnd != end())
                nSize = pNewEnd - pData;
        }
        else if (nNewSize > nSize)
        {
            sub_000000014088CA20(reinterpret_cast<Array_000000014088CAD0*>(this), nNewSize);
            Item_1408C92C0* pNewEnd = pData + nNewSize;
            for (Item_1408C92C0* p = end(); p != pNewEnd; ++p)
                new (p) Item_1408C92C0();
            nSize = nNewSize;
        }
    }
};

inline bool Equivalent(const Item_1408C92C0& tLeft, const Item_1408C92C0& tRight)
{
    const int nRight = tRight.nKey;
    return !(tLeft.nKey < nRight) && !(nRight < tLeft.nKey);
}

inline Item_1408C92C0* AdjacentFind(Item_1408C92C0* pFirst, Item_1408C92C0* pLast)
{
    if (pFirst != pLast)
    {
        for (Item_1408C92C0* pNext = pFirst + 1; pNext != pLast; ++pFirst, ++pNext)
        {
            if (Equivalent(*pFirst, *pNext))
                return pFirst;
        }
    }
    return pLast;
}

inline Item_1408C92C0* Unique(Item_1408C92C0* pFirst, Item_1408C92C0* pLast)
{
    pFirst = AdjacentFind(pFirst, pLast);
    if (pFirst != pLast)
    {
        Item_1408C92C0* pFirstb = pFirst;
        while (++pFirst != pLast)
        {
            if (!Equivalent(*pFirstb, *pFirst))
                *++pFirstb = *pFirst;
        }
        return ++pFirstb;
    }
    return pLast;
}

// 0x000000014088C5C0
void sub_000000014088C5C0(SortedArray_14088C5C0* pThis)
{
    sub_00000001408C37D0(pThis->begin(), pThis->end(), pThis->end() - pThis->begin(), pThis->tLess);
    Item_1408C92C0* pNewEnd = Unique(pThis->begin(), pThis->end());
    pThis->Resize(pNewEnd - pThis->pData);
}
