// Inserts a (key, value) pair into a sorted flat map of 16-byte entries: a binary search finds the first entry whose
#include <new>
// key is not below the new one; an equal key returns that entry and false, otherwise the pair goes in there.
struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Item_1408D2850
{
    unsigned int n00;                       // 0x00
    void* p08;                              // 0x08

    Item_1408D2850() = default;
    __forceinline Item_1408D2850(const unsigned int& nKey, void* const& pValue) : n00(nKey), p08(pValue) {}

    __forceinline Item_1408D2850& operator=(const Item_1408D2850& t)
    {
        n00 = t.n00;
        p08 = t.p08;
        return *this;
    }
};

struct Gap_1408D2850
{
    Item_1408D2850* pFirst;                 // 0x00
    Item_1408D2850* pAssign;                // 0x08
    Item_1408D2850* pLast;                  // 0x10
};

struct Array_00000001408D2C50;
void* sub_00000001408D2C50(Array_00000001408D2C50* pThis, unsigned long long nRequired);   // 0x00000001408D2C50

struct InsertResult_1408C3880
{
    Item_1408D2850* pWhere;                 // 0x00
    bool bInserted;                         // 0x08
};

struct Vector_1408D2850
{
    Item_1408D2850* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            Item_1408D2850* pNew = static_cast<Item_1408D2850*>(sub_00000001408D2C50(reinterpret_cast<Array_00000001408D2C50*>(this), nRequired));
            Item_1408D2850* pTo = pNew;
            for (Item_1408D2850* p = pData, *pOldEnd = pData + nSize; p != pOldEnd; ++p, ++pTo)
                *pTo = *p;
            if (!bNotOwned)
                g_0000000141E36910->Free(pData);
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Gap_1408D2850 InsertGap(Item_1408D2850* pWhere);   // 0x00000001408D2850
    InsertResult_1408C3880 Insert(const unsigned int& nKey, void* const& pValue);
};

// 0x00000001408C3880
InsertResult_1408C3880 Vector_1408D2850::Insert(const unsigned int& nKey, void* const& pValue)
{
    Item_1408D2850 tItem(nKey, pValue);
    Item_1408D2850* pFirst = pData;
    Item_1408D2850* pEnd = pData + nSize;
    Item_1408D2850* pLast = pEnd;
    while (pFirst != pLast)
    {
        Item_1408D2850* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->n00 < tItem.n00)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    const long long nIndex = pFirst - pData;
    if (pFirst == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (&pData[nSize]) Item_1408D2850(tItem);
        ++nSize;
    }
    else
    {
        if (!(tItem.n00 < pFirst->n00))
            return { pFirst, false };
        Gap_1408D2850 tGap = InsertGap(pFirst);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Item_1408D2850(tItem);
        else
            *tGap.pFirst = tItem;
    }
    return { pData + nIndex, true };
}
