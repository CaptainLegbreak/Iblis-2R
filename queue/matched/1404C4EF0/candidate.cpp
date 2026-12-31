#include <new>
struct RefCount_1404C6250;
struct SharedPtr_1404C6250
{
    void* pObject;                          // 0x00
    RefCount_1404C6250* pRep;               // 0x08

    __forceinline SharedPtr_1404C6250(SharedPtr_1404C6250&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
struct Holder_1404C6250
{
    void* pKey;                             // 0x00
    SharedPtr_1404C6250 tShared;            // 0x08

    __forceinline Holder_1404C6250(Holder_1404C6250&& tOther) : pKey(tOther.pKey), tShared(static_cast<SharedPtr_1404C6250&&>(tOther.tShared)) {}
};
Holder_1404C6250* sub_00000001404C6250(Holder_1404C6250* pThis, Holder_1404C6250* pOther);   // 0x00000001404C6250
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1404C4EF0
{
    Holder_1404C6250* pFirst;               // 0x00
    Holder_1404C6250* pMemory;              // 0x08
    Holder_1404C6250* pLast;                // 0x10
};
struct Array_1404C6780;
void sub_00000001404C5D00(Array_1404C6780* p, unsigned long long required);   // 0x00000001404C5D00
struct Result_1404C4EF0
{
    Holder_1404C6250* pWhere;               // 0x00
    bool bInserted;                         // 0x08
};
// A sorted array used as a map.
struct Table_1404C4EF0
{
    Holder_1404C6250* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1404C4EF0 sub_00000001404C67F0(Holder_1404C6250* pWhere);   // 0x00000001404C67F0

    __forceinline Holder_1404C6250* begin() { return pData; }
    __forceinline Holder_1404C6250* end() { return pData + nSize; }
    __forceinline Holder_1404C6250* LowerBound(void* const& pKey)
    {
        Holder_1404C6250* pLower = begin();
        Holder_1404C6250* pLast = pLower + nSize;
        while (pLower != pLast)
        {
            Holder_1404C6250* pMiddle = pLower + (pLast - pLower) / 2;
            if (pMiddle->pKey < pKey)
                pLower = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pLower;
    }
    __forceinline void PushBack(Holder_1404C6250&& tItem)
    {
        if (nSize == nCapacity)
            sub_00000001404C5D00(reinterpret_cast<Array_1404C6780*>(this), nCapacity + 1);
        new (&pData[nSize]) Holder_1404C6250(static_cast<Holder_1404C6250&&>(tItem));
        ++nSize;
    }
    __forceinline Holder_1404C6250* InsertAt(Holder_1404C6250* pWhere, Holder_1404C6250&& tItem)
    {
        const long long nIndex = pWhere - pData;
        const Gap_1404C4EF0 tGap = sub_00000001404C67F0(pWhere);
        if (tGap.pFirst == tGap.pMemory)
            new (tGap.pMemory) Holder_1404C6250(static_cast<Holder_1404C6250&&>(tItem));
        else
            sub_00000001404C6250(tGap.pFirst, &tItem);
        return pData + nIndex;
    }
    Result_1404C4EF0 sub_00000001404C4EF0(Holder_1404C6250&& tItem);
};

// Adds an entry unless its key is there already.
// Debug twin: 0x000000014112AAE0
// 0x00000001404C4EF0
Result_1404C4EF0 Table_1404C4EF0::sub_00000001404C4EF0(Holder_1404C6250&& tItem)
{
    Result_1404C4EF0 tResult;
    Holder_1404C6250* const pBegin = begin();
    Holder_1404C6250* const pEnd = end();
    Holder_1404C6250* pWhere = LowerBound(tItem.pKey);
    const long long nIndex = pWhere - pBegin;
    if (pWhere == pEnd)
    {
        PushBack(static_cast<Holder_1404C6250&&>(tItem));
        tResult.pWhere = begin() + nIndex;
        tResult.bInserted = true;
        return tResult;
    }
    if (!(tItem.pKey < pWhere->pKey))
    {
        tResult.pWhere = pWhere;
        tResult.bInserted = false;
        return tResult;
    }
    tResult.pWhere = InsertAt(pWhere, static_cast<Holder_1404C6250&&>(tItem));
    tResult.bInserted = true;
    return tResult;
}
