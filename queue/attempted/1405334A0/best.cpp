// iblis: std:c++17
// Inserts a record into an array kept sorted by its two leading numbers, unless one with the same key is there; returns
// where it is and whether it was added.
#include <new>
struct Part_140534B80
{
    int t00;   // 0x00
    int t04;   // 0x04
};
struct Entry_140534B80
{
    Part_140534B80 t00;   // 0x00
    float t08;   // 0x08

    __forceinline Entry_140534B80(const Entry_140534B80& o) : t00(o.t00), t08(o.t08) {}
    __forceinline Entry_140534B80& operator=(const Entry_140534B80& o)
    {
        t00 = o.t00;
        t08 = o.t08;
        return *this;
    }
};
static __forceinline int Less(const Entry_140534B80& a, const Entry_140534B80& b)
{
    if (a.t00.t00 < b.t00.t00)
        return true;
    if (a.t00.t00 > b.t00.t00)
        return false;
    return a.t00.t04 < b.t00.t04;
}

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140534B80
{
    Entry_140534B80* pFirst;                        // 0x00
    Entry_140534B80* pAssign;                       // 0x08
    Entry_140534B80* pLast;                         // 0x10
};
struct Raw_1405334A0
{
    int a[3];
};
struct Inserted_1405334A0
{
    Entry_140534B80* pWhere;                // 0x00
    bool bInserted;                         // 0x08
};
struct Vector_0000000140533D80
{
    void Reserve(unsigned long long nRequired);   // 0x0000000140533D80
};
struct Vector_140534B80
{
    Entry_140534B80* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140534B80 InsertGap(Entry_140534B80* pPosition);   // 0x0000000140534B80
    Inserted_1405334A0 Insert(const Entry_140534B80& tNew);
};

// 0x00000001405334A0
Inserted_1405334A0 Vector_140534B80::Insert(const Entry_140534B80& tNew)
{
    Entry_140534B80* o_pBegin = pData;
    Entry_140534B80*& pBegin = o_pBegin;
    Entry_140534B80* const pEnd = pBegin + nSize;
    Entry_140534B80* pLower = pBegin;
    Entry_140534B80* pLast = pEnd;
    while (pLower != pLast)
    {
        Entry_140534B80* pMiddle = pLower + (pLast - pLower) / 2;
        if ((unsigned char)Less(*pMiddle, tNew))
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    const long long nAt = pLower - pBegin;
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            ((Vector_0000000140533D80*)this)->Reserve(nCapacity + 1);
        *(Raw_1405334A0*)(pData + nSize) = *(const Raw_1405334A0*)&tNew;
        ++nSize;
    }
    else
    {
        const unsigned char bLess = (unsigned char)Less(tNew, *pLower);
        if (!bLess)
            return Inserted_1405334A0{ pLower, (bool)bLess };
        const Gap_140534B80 tGap = InsertGap(pLower);
        Entry_140534B80* const pLive = tGap.pFirst;
        Entry_140534B80* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Entry_140534B80(tNew);
        else
            *pLive = tNew;
    }
    return Inserted_1405334A0{ pData + nAt, true };
}
