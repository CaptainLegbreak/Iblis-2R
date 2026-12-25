struct Record_140BB3B20;
void sub_0000000140BB3B20(Record_140BB3B20* pRecord, Record_140BB3B20* pOther);   // 0x0000000140BB3B20
struct Settings_140BB3C90
{
    Settings_140BB3C90& operator=(Settings_140BB3C90&& tOther);   // 0x0000000140BB3C90
};
struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pObject);   // 0x0000000140B89DF0

struct Item_140BA05A0
{
    char aData[0xF0];
};
struct Ring_140BA05A0;
struct Iterator_140BA05A0
{
    Ring_140BA05A0* pRing;
    unsigned long long nIndex;

    // How many places after the ring's first item this one is.
    __forceinline unsigned long long Distance() const;
    __forceinline bool operator<(const Iterator_140BA05A0& t) const { return Distance() < t.Distance(); }
};
// A ring of up to 16 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140BA05A0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140BA05A0 aItems[17];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 17 - 1 ? 0 : n + 1; }
    __forceinline static unsigned long long Previous(unsigned long long n) 
    {
        if (n-- == 0)
            n = 17 - 1;
        return n;
    }
    __forceinline Item_140BA05A0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140BA05A0 Make(unsigned long long n) { return Iterator_140BA05A0{this, n}; }
    void CloseGapFromFront(const Iterator_140BA05A0& tFirst, const Iterator_140BA05A0& tLast);
};
__forceinline unsigned long long Iterator_140BA05A0::Distance() const
{
    const unsigned long long n = nIndex;
    const unsigned long long nStart = pRing->nHead;
    return (n < nStart ? n + 17 : n) - nStart;
}
// The one nearer to the ring's first item.
__forceinline Iterator_140BA05A0 Min_140BA05A0(const Iterator_140BA05A0& tLeft, const Iterator_140BA05A0& tRight)
{
    alignas(16) Iterator_140BA05A0 b = tRight;
    alignas(16) Iterator_140BA05A0 a = tLeft;
    const Iterator_140BA05A0& tNearer = b < a ? b : a;
    return tNearer;
}
// Closes the gap that destroyed items leave, by moving the items before it up: the last are constructed in the gap, the rest
// assigned to items already moved. Then destroys what is left over at the front.
// 0x0000000140BA05A0
void Ring_140BA05A0::CloseGapFromFront(const Iterator_140BA05A0& tFirst, const Iterator_140BA05A0& tLast)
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
        Record_140BB3B20* const pTo = reinterpret_cast<Record_140BB3B20*>(At(nTo));
        nFrom = Previous(nFrom);
        sub_0000000140BB3B20(pTo, reinterpret_cast<Record_140BB3B20*>(At(nFrom)));
        nStart = nHead;
    }
    const unsigned long long nEnd = nHead;
    while (nEnd != nFrom)
    {
        nFrom = Previous(nFrom);
        Item_140BA05A0* const pFrom = At(nFrom);
        nTo = Previous(nTo);
        reinterpret_cast<Settings_140BB3C90*>(At(nTo))->operator=(reinterpret_cast<Settings_140BB3C90&&>(*pFrom));
    }
    const Iterator_140BA05A0 itTo = Make(nTo);
    const Iterator_140BA05A0 itEnd = Min_140BA05A0(itTo, tFirst);
    for (unsigned long long n = nHead; n != itEnd.nIndex; n = Next(n))
        sub_0000000140B89DF0(reinterpret_cast<Object_140B89DF0*>(At(n)));
    nHead = nTo;
    if (nTo == nTail)
    {
        nTail = 0;
        nHead = 0;
    }
}
