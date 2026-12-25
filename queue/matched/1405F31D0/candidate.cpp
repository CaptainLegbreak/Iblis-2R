struct Record_1405EE4E0;
void sub_00000001405EE4E0(Record_1405EE4E0* pRecord, Record_1405EE4E0* pOther);   // 0x00000001405EE4E0
struct Record_1405EE790;
Record_1405EE790* sub_00000001405EE790(Record_1405EE790* pThis, Record_1405EE790* pRight);   // 0x00000001405EE790
struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F31D0
{
    char aData[0x2E8];
};
struct Ring_1405F31D0;
struct Iterator_1405F31D0
{
    Ring_1405F31D0* pRing;
    unsigned long long nIndex;

    // How many places after the ring's first item this one is.
    __forceinline unsigned long long Distance() const;
    __forceinline bool operator<(const Iterator_1405F31D0& t) const { const unsigned long long nOther = t.Distance(); return Distance() < nOther; }
};
// A ring of up to 1024 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F31D0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F31D0 aItems[1025];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 1025 - 1 ? 0 : n + 1; }
    __forceinline static unsigned long long Previous(unsigned long long n) 
    {
        if (n-- == 0)
            n = 1025 - 1;
        return n;
    }
    __forceinline Item_1405F31D0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_1405F31D0 Make(unsigned long long n) { return Iterator_1405F31D0{this, n}; }
    void CloseGapFromFront(const Iterator_1405F31D0& tFirst, const Iterator_1405F31D0& tLast);
};
__forceinline unsigned long long Iterator_1405F31D0::Distance() const
{
    const unsigned long long n = nIndex; const unsigned long long nStart = pRing->nHead;
    return (n < nStart ? n + 1025 : n) - nStart;
}
// The one nearer to the ring's first item.
__forceinline Iterator_1405F31D0 Min_1405F31D0(const Iterator_1405F31D0& tLeft, const Iterator_1405F31D0& tRight)
{
    alignas(16) Iterator_1405F31D0 b = tRight;
    alignas(16) Iterator_1405F31D0 a = tLeft;
    const Iterator_1405F31D0* pNearer = &b; if (!(b < a)) pNearer = &a; const Iterator_1405F31D0& tNearer = *pNearer;
    return tNearer;
}
// Closes the gap that destroyed items leave, by moving the items before it up: the last are constructed in the gap, the rest
// assigned to items already moved. Then destroys what is left over at the front.
// 0x00000001405F31D0
void Ring_1405F31D0::CloseGapFromFront(const Iterator_1405F31D0& tFirst, const Iterator_1405F31D0& tLast)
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
        Record_1405EE4E0* const pTo = reinterpret_cast<Record_1405EE4E0*>(At(nTo));
        nFrom = Previous(nFrom);
        sub_00000001405EE4E0(pTo, reinterpret_cast<Record_1405EE4E0*>(At(nFrom)));
        nStart = nHead;
    }
    const unsigned long long nEnd = nHead;
    while (nEnd != nFrom)
    {
        nFrom = Previous(nFrom);
        Item_1405F31D0* const pFrom = At(nFrom);
        nTo = Previous(nTo);
        sub_00000001405EE790(reinterpret_cast<Record_1405EE790*>(At(nTo)), reinterpret_cast<Record_1405EE790*>(pFrom));
    }
    const Iterator_1405F31D0 itTo = Make(nTo);
    const Iterator_1405F31D0 itEnd = Min_1405F31D0(itTo, tFirst);
    for (unsigned long long n = nHead; n != itEnd.nIndex; n = Next(n))
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(At(n)));
    nHead = nTo;
    if (nTo == nTail)
    {
        nTail = 0;
        nHead = 0;
    }
}
