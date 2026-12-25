struct Record_140B96270;
void sub_0000000140B96270(Record_140B96270* pRecord, Record_140B96270* pOther);   // 0x0000000140B96270
struct Record_140B96360;
Record_140B96360* sub_0000000140B96360(Record_140B96360* pThis, Record_140B96360* pOther);   // 0x0000000140B96360
// iblis: differs the callers pass two arguments; the matched body's other three are never read
struct Object_140B99010;
void sub_0000000140B99010(Object_140B99010* pObject);   // 0x0000000140B99010

struct Item_140BA0010
{
    char aData[0xE8];
};
struct Ring_140BA0010;
struct Iterator_140BA0010
{
    Ring_140BA0010* pRing;
    unsigned long long nIndex;

    // How many places after the ring's first item this one is.
    __forceinline unsigned long long Distance() const;
    __forceinline bool operator<(const Iterator_140BA0010& t) const { return Distance() < t.Distance(); }
};
// A ring of up to 100 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140BA0010
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140BA0010 aItems[101];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 101 - 1 ? 0 : n + 1; }
    __forceinline static unsigned long long Previous(unsigned long long n) 
    {
        if (n-- == 0)
            n = 101 - 1;
        return n;
    }
    __forceinline Item_140BA0010* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140BA0010 Make(unsigned long long n) { return Iterator_140BA0010{this, n}; }
    void CloseGapFromFront(const Iterator_140BA0010& tFirst, const Iterator_140BA0010& tLast);
};
__forceinline unsigned long long Iterator_140BA0010::Distance() const
{
    const unsigned long long n = nIndex;
    const unsigned long long nStart = pRing->nHead;
    return (n < nStart ? n + 101 : n) - nStart;
}
// The one nearer to the ring's first item.
__forceinline Iterator_140BA0010 Min_140BA0010(const Iterator_140BA0010& tLeft, const Iterator_140BA0010& tRight)
{
    alignas(16) Iterator_140BA0010 b = tRight;
    alignas(16) Iterator_140BA0010 a = tLeft;
    const Iterator_140BA0010& tNearer = b < a ? b : a;
    return tNearer;
}
// Closes the gap that destroyed items leave, by moving the items before it up: the last are constructed in the gap, the rest
// assigned to items already moved. Then destroys what is left over at the front.
// 0x0000000140BA0010
void Ring_140BA0010::CloseGapFromFront(const Iterator_140BA0010& tFirst, const Iterator_140BA0010& tLast)
{
    const unsigned long long nFirst = tFirst.nIndex;
    unsigned long long nTo = tLast.nIndex;
    if (nFirst == nTo)
        return;
    unsigned long long nFrom = nFirst;
    unsigned long long nStart = nHead;
    while (nFrom != nStart && nTo != nFirst)
    {
        nTo = Previous(nTo);
        Record_140B96270* const pTo = reinterpret_cast<Record_140B96270*>(At(nTo));
        nFrom = Previous(nFrom);
        sub_0000000140B96270(pTo, reinterpret_cast<Record_140B96270*>(At(nFrom)));
        nStart = nHead;
    }
    const unsigned long long nEnd = nHead;
    while (nEnd != nFrom)
    {
        nFrom = Previous(nFrom);
        Item_140BA0010* const pFrom = At(nFrom);
        nTo = Previous(nTo);
        sub_0000000140B96360(reinterpret_cast<Record_140B96360*>(At(nTo)), reinterpret_cast<Record_140B96360*>(pFrom));
    }
    const Iterator_140BA0010 itTo = Make(nTo);
    const Iterator_140BA0010 itEnd = Min_140BA0010(itTo, tFirst);
    for (unsigned long long n = nHead; n != itEnd.nIndex; n = Next(n))
        sub_0000000140B99010(reinterpret_cast<Object_140B99010*>(At(n)));
    nHead = nTo;
    if (nTo == nTail)
    {
        nTail = 0;
        nHead = 0;
    }
}
