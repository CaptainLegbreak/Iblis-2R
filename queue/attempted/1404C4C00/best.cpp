// iblis: std:c++17
// Inserts a record into an array kept sorted by its two leading numbers, unless one with the same key is there; returns
// where it is and whether it was added.
#include <new>
struct Part_1404C62E0
{
    int t00;   // 0x00
    int t04;   // 0x04
};
struct Entry_1404C62E0
{
    Part_1404C62E0 t00;   // 0x00
    float t08;   // 0x08

    __forceinline Entry_1404C62E0(const Entry_1404C62E0& o) : t00(o.t00), t08(o.t08) {}
    __forceinline Entry_1404C62E0& operator=(const Entry_1404C62E0& o)
    {
        t00 = o.t00;
        t08 = o.t08;
        return *this;
    }
};
static __forceinline int Less(const Entry_1404C62E0& a, const Entry_1404C62E0& b)
{
    if (a.t00.t00 < b.t00.t00)
        return true;
    if (a.t00.t00 > b.t00.t00)
        return false;
    return a.t00.t04 < b.t00.t04;
}

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404C62E0
{
    Entry_1404C62E0* pFirst;                        // 0x00
    Entry_1404C62E0* pAssign;                       // 0x08
    Entry_1404C62E0* pLast;                         // 0x10
};
struct Raw_1404C4C00
{
    int a[3];
};
struct Inserted_1404C4C00
{
    Entry_1404C62E0* pWhere;                // 0x00
    bool bInserted;                         // 0x08
};
struct Vector_00000001404C54E0
{
    void Reserve(unsigned long long nRequired);   // 0x00000001404C54E0
};
struct Vector_1404C62E0
{
    Entry_1404C62E0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1404C62E0 InsertGap(Entry_1404C62E0* pPosition);   // 0x00000001404C62E0
    Inserted_1404C4C00 Insert(const Entry_1404C62E0& tNew);
};

// 0x00000001404C4C00
Inserted_1404C4C00 Vector_1404C62E0::Insert(const Entry_1404C62E0& tNew)
{
    Entry_1404C62E0* o_pBegin = pData;
    Entry_1404C62E0*& pBegin = o_pBegin;
    Entry_1404C62E0* const pEnd = pBegin + nSize;
    Entry_1404C62E0* pLower = pBegin;
    Entry_1404C62E0* pLast = pEnd;
    while (pLower != pLast)
    {
        Entry_1404C62E0* pMiddle = pLower + (pLast - pLower) / 2;
        if ((unsigned char)Less(*pMiddle, tNew))
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    const long long nAt = pLower - pBegin;
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            ((Vector_00000001404C54E0*)this)->Reserve(nCapacity + 1);
        *(Raw_1404C4C00*)(pData + nSize) = *(const Raw_1404C4C00*)&tNew;
        ++nSize;
    }
    else
    {
        const unsigned char bLess = (unsigned char)Less(tNew, *pLower);
        if (!bLess)
            return Inserted_1404C4C00{ pLower, (bool)bLess };
        const Gap_1404C62E0 tGap = InsertGap(pLower);
        Entry_1404C62E0* const pLive = tGap.pFirst;
        Entry_1404C62E0* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Entry_1404C62E0(tNew);
        else
            *pLive = tNew;
    }
    return Inserted_1404C4C00{ pData + nAt, true };
}
