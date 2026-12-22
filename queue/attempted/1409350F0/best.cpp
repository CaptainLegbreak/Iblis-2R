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
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

struct Item_140944180
{
    unsigned int n00;                       // 0x00
    void* p08;                              // 0x08

    Item_140944180() = default;
    __forceinline Item_140944180(const unsigned int& nKey, void* const& pValue) : n00(nKey), p08(pValue) {}

    __forceinline Item_140944180& operator=(const Item_140944180& t)
    {
        n00 = t.n00;
        p08 = t.p08;
        return *this;
    }
};

struct Gap_140944180
{
    Item_140944180* pFirst;                 // 0x00
    Item_140944180* pAssign;                // 0x08
    Item_140944180* pLast;                  // 0x10
};

struct Array_0000000140944580;
void* sub_0000000140944580(Array_0000000140944580* pThis, unsigned long long nRequired);   // 0x0000000140944580

struct InsertResult_1409350F0
{
    Item_140944180* pWhere;                 // 0x00
    bool bInserted;                         // 0x08
};

struct Vector_140944180
{
    Item_140944180* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            Item_140944180* pNew = static_cast<Item_140944180*>(sub_0000000140944580(reinterpret_cast<Array_0000000140944580*>(this), nRequired));
            Item_140944180* pTo = pNew;
            for (Item_140944180* p = pData, *pOldEnd = pData + nSize; p != pOldEnd; ++p, ++pTo)
                *pTo = *p;
            if (!bNotOwned)
                g_0000000141F25B80->Free(pData);
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Gap_140944180 InsertGap(Item_140944180* pWhere);   // 0x0000000140944180
    InsertResult_1409350F0 Insert(const unsigned int& nKey, void* const& pValue);
};

// 0x00000001409350F0
InsertResult_1409350F0 Vector_140944180::Insert(const unsigned int& nKey, void* const& pValue)
{
    Item_140944180 tItem(nKey, pValue);
    Item_140944180* pFirst = pData;
    Item_140944180* pEnd = pData + nSize;
    Item_140944180* pLast = pEnd;
    while (pFirst != pLast)
    {
        Item_140944180* pMiddle = pFirst + (pLast - pFirst) / 2;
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
        new (&pData[nSize]) Item_140944180(tItem);
        ++nSize;
    }
    else
    {
        if (!(tItem.n00 < pFirst->n00))
            return { pFirst, false };
        Gap_140944180 tGap = InsertGap(pFirst);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Item_140944180(tItem);
        else
            *tGap.pFirst = tItem;
    }
    return { pData + nIndex, true };
}
