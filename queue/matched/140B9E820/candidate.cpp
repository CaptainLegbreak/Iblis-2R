struct Record_140B96360;
Record_140B96360* sub_0000000140B96360(Record_140B96360* pThis, Record_140B96360* pOther);   // 0x0000000140B96360
// iblis: differs the callers pass two arguments; the matched body's other three are never read
struct Object_140B99010;
void sub_0000000140B99010(Object_140B99010* pObject);   // 0x0000000140B99010

struct Item_140B9E820
{
    char aData[0xE8];
};
struct Ring_140B9E820;
struct Iterator_140B9E820
{
    Ring_140B9E820* pRing;
    unsigned long long nIndex;
};
// A ring of up to 100 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140B9E820
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140B9E820 aItems[101];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 101 - 1 ? 0 : n + 1; }
    __forceinline static unsigned long long Previous(unsigned long long n)
    {
        if (n-- == 0)
            n = 101 - 1;
        return n;
    }
    __forceinline Item_140B9E820* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140B9E820 Make(unsigned long long n) { return Iterator_140B9E820{this, n}; }
    __forceinline Iterator_140B9E820 Place(unsigned long long n)
    {
        Iterator_140B9E820 it;
        it.nIndex = n;
        it.pRing = this;
        return it;
    }
    void CloseGapFromFront(Iterator_140B9E820 tFirst, Iterator_140B9E820 tLast);   // 0x0000000140BA0010
    void CloseGapFromBack(Iterator_140B9E820 tFirst, Iterator_140B9E820 tLast);   // 0x0000000140BA01D0
    Iterator_140B9E820 Erase(const Iterator_140B9E820& tFirst, const Iterator_140B9E820& tLast);
};
__forceinline void DestroyRange_140B9E820(const Iterator_140B9E820& tFirst, const Iterator_140B9E820& tLast)
{
    Iterator_140B9E820 itEnd = tLast;
    alignas(16) Iterator_140B9E820 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B99010(reinterpret_cast<Object_140B99010*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 101)
            it.nIndex = 0;
    }
}
// How many places after the one the ring starts at.
__forceinline long long Offset_140B9E820(unsigned long long n, unsigned long long nStart)
{
    return (n < nStart ? n + 101 : n) - nStart;
}
__forceinline long long OffsetFrom_140B9E820(unsigned long long n, const unsigned long long& nHead)
{
    const unsigned long long nStart = nHead;
    if (n < nStart)
        n += 101;
    n -= nStart;
    return n;
}
__forceinline void CloseFront_140B9E820(Ring_140B9E820* pRing, const Iterator_140B9E820& tFirst, const Iterator_140B9E820& tLast)
{
    alignas(16) Iterator_140B9E820 itLast = tLast;
    pRing->CloseGapFromFront(tFirst, itLast);
}
__forceinline void CloseBack_140B9E820(Ring_140B9E820* pRing, const Iterator_140B9E820& tFirst, const Iterator_140B9E820& tLast)
{
    alignas(16) Iterator_140B9E820 itFirst = tFirst;
    pRing->CloseGapFromBack(itFirst, tLast);
}
struct Place_140B9E820
{
    unsigned long long n;
};
// Erases the items from the first place up to the last: assigns the items of the shorter side over them and destroys what is
// left at that end. Returns the place after the erased ones.
// 0x0000000140B9E820
Iterator_140B9E820 Ring_140B9E820::Erase(const Iterator_140B9E820& tFirst, const Iterator_140B9E820& tLast)
{
    const unsigned long long nFirst = tFirst.nIndex;
    const unsigned long long nLast = tLast.nIndex;
    if (nFirst == nLast)
        return Make(nFirst);
    const long long nBefore = Offset_140B9E820(tFirst.nIndex, tFirst.pRing->nHead);
    const long long nAfter = OffsetFrom_140B9E820(nTail, nHead) - OffsetFrom_140B9E820(tLast.nIndex, tLast.pRing->nHead);
    if (nBefore < nAfter)
    {
        unsigned long long nTo = nLast;
        unsigned long long nFrom = nFirst;
        const unsigned long long nEnd = nHead;
        while (nEnd != nFrom)
        {
            nFrom = Previous(nFrom);
            Item_140B9E820* const pFrom = At(nFrom);
            nTo = Previous(nTo);
            sub_0000000140B96360(reinterpret_cast<Record_140B96360*>(At(nTo)), reinterpret_cast<Record_140B96360*>(pFrom));
        }
        for (unsigned long long n = nHead; n != nTo; n = Next(n))
            sub_0000000140B99010(reinterpret_cast<Object_140B99010*>(At(n)));
        CloseFront_140B9E820(this, Make(nHead), Make(nTo));
        return Place(nLast);
    }
    const Iterator_140B9E820 itFirst = Make(nFirst);
    Iterator_140B9E820 itNext = itFirst;
    Place_140B9E820 tTo = {itNext.nIndex};
    unsigned long long nFrom = nLast;
    const unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        sub_0000000140B96360(reinterpret_cast<Record_140B96360*>(At(tTo.n)), reinterpret_cast<Record_140B96360*>(At(nFrom)));
        tTo.n = Next(tTo.n);
        nFrom = Next(nFrom);
    }
    const unsigned long long nTo = tTo.n;
    DestroyRange_140B9E820(Make(nTo), Make(nTail));
    const Iterator_140B9E820 itTo = Make(nTo);
    CloseBack_140B9E820(this, itTo, Make(nTail));
    return Place(itFirst.nIndex);
}
