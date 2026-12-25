struct Settings_140BB3C90
{
    Settings_140BB3C90& operator=(Settings_140BB3C90&& tOther);   // 0x0000000140BB3C90
};
struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pObject);   // 0x0000000140B89DF0

struct Item_140B9EB30
{
    char aData[0xF0];
};
struct Ring_140B9EB30;
struct Iterator_140B9EB30
{
    Ring_140B9EB30* pRing;
    unsigned long long nIndex;
};
// A ring of up to 16 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140B9EB30
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140B9EB30 aItems[17];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 17 - 1 ? 0 : n + 1; }
    __forceinline static unsigned long long Previous(unsigned long long n)
    {
        if (n-- == 0)
            n = 17 - 1;
        return n;
    }
    __forceinline Item_140B9EB30* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140B9EB30 Make(unsigned long long n) { return Iterator_140B9EB30{this, n}; }
    __forceinline Iterator_140B9EB30 Place(unsigned long long n)
    {
        Iterator_140B9EB30 it;
        it.nIndex = n;
        it.pRing = this;
        return it;
    }
    void CloseGapFromFront(Iterator_140B9EB30 tFirst, Iterator_140B9EB30 tLast);   // 0x0000000140BA05A0
    void CloseGapFromBack(Iterator_140B9EB30 tFirst, Iterator_140B9EB30 tLast);   // 0x0000000140BA0760
    Iterator_140B9EB30 Erase(const Iterator_140B9EB30& tFirst, const Iterator_140B9EB30& tLast);
};
__forceinline void DestroyRange_140B9EB30(const Iterator_140B9EB30& tFirst, const Iterator_140B9EB30& tLast)
{
    Iterator_140B9EB30 itEnd = tLast;
    alignas(16) Iterator_140B9EB30 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B89DF0(reinterpret_cast<Object_140B89DF0*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 17)
            it.nIndex = 0;
    }
}
// How many places after the one the ring starts at.
__forceinline long long Offset_140B9EB30(unsigned long long n, unsigned long long nStart)
{
    return (n < nStart ? n + 17 : n) - nStart;
}
__forceinline long long OffsetFrom_140B9EB30(unsigned long long n, const unsigned long long& nHead)
{
    const unsigned long long nStart = nHead;
    if (n < nStart)
        n += 17;
    n -= nStart;
    return n;
}
__forceinline void CloseFront_140B9EB30(Ring_140B9EB30* pRing, const Iterator_140B9EB30& tFirst, const Iterator_140B9EB30& tLast)
{
    alignas(16) Iterator_140B9EB30 itLast = tLast;
    pRing->CloseGapFromFront(tFirst, itLast);
}
__forceinline void CloseBack_140B9EB30(Ring_140B9EB30* pRing, const Iterator_140B9EB30& tFirst, const Iterator_140B9EB30& tLast)
{
    alignas(16) Iterator_140B9EB30 itFirst = tFirst;
    pRing->CloseGapFromBack(itFirst, tLast);
}
struct Place_140B9EB30
{
    unsigned long long n;
};
// Erases the items from the first place up to the last: assigns the items of the shorter side over them and destroys what is
// left at that end. Returns the place after the erased ones.
// 0x0000000140B9EB30
Iterator_140B9EB30 Ring_140B9EB30::Erase(const Iterator_140B9EB30& tFirst, const Iterator_140B9EB30& tLast)
{
    const unsigned long long nFirst = tFirst.nIndex;
    const unsigned long long nLast = tLast.nIndex;
    if (nFirst == nLast)
        return Make(nFirst);
    const long long nBefore = Offset_140B9EB30(tFirst.nIndex, tFirst.pRing->nHead);
    const long long nAfter = OffsetFrom_140B9EB30(nTail, nHead) - OffsetFrom_140B9EB30(tLast.nIndex, tLast.pRing->nHead);
    if (nBefore < nAfter)
    {
        unsigned long long nTo = nLast;
        unsigned long long nFrom = nFirst;
        const unsigned long long nEnd = nHead;
        while (nEnd != nFrom)
        {
            nFrom = Previous(nFrom);
            Item_140B9EB30* const pFrom = At(nFrom);
            nTo = Previous(nTo);
            reinterpret_cast<Settings_140BB3C90*>(At(nTo))->operator=(reinterpret_cast<Settings_140BB3C90&&>(*pFrom));
        }
        for (unsigned long long n = nHead; n != nTo; n = Next(n))
            sub_0000000140B89DF0(reinterpret_cast<Object_140B89DF0*>(At(n)));
        CloseFront_140B9EB30(this, Make(nHead), Make(nTo));
        return Place(nLast);
    }
    const Iterator_140B9EB30 itFirst = Make(nFirst);
    Iterator_140B9EB30 itNext = itFirst;
    Place_140B9EB30 tTo = {itNext.nIndex};
    unsigned long long nFrom = nLast;
    const unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        reinterpret_cast<Settings_140BB3C90*>(At(tTo.n))->operator=(reinterpret_cast<Settings_140BB3C90&&>(*At(nFrom)));
        tTo.n = Next(tTo.n);
        nFrom = Next(nFrom);
    }
    const unsigned long long nTo = tTo.n;
    DestroyRange_140B9EB30(Make(nTo), Make(nTail));
    const Iterator_140B9EB30 itTo = Make(nTo);
    CloseBack_140B9EB30(this, itTo, Make(nTail));
    return Place(itFirst.nIndex);
}
