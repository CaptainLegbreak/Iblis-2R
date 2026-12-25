struct Record_1405EE790;
Record_1405EE790* sub_00000001405EE790(Record_1405EE790* pThis, Record_1405EE790* pRight);   // 0x00000001405EE790
struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F28D0
{
    char aData[0x2E8];
};
struct Ring_1405F28D0;
struct Iterator_1405F28D0
{
    Ring_1405F28D0* pRing;
    unsigned long long nIndex;
};
// A ring of up to 18 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F28D0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F28D0 aItems[19];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 19 - 1 ? 0 : n + 1; }
    __forceinline static unsigned long long Previous(unsigned long long n)
    {
        if (n-- == 0)
            n = 19 - 1;
        return n;
    }
    __forceinline Item_1405F28D0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_1405F28D0 Make(unsigned long long n) { return Iterator_1405F28D0{this, n}; }
    __forceinline Iterator_1405F28D0 Place(unsigned long long n)
    {
        Iterator_1405F28D0 it;
        it.nIndex = n;
        it.pRing = this;
        return it;
    }
    void CloseGapFromFront(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast);   // 0x00000001405F3770
    void CloseGapFromBack(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast);   // 0x00000001405F3930
    Iterator_1405F28D0 Erase(const Iterator_1405F28D0& tFirst, const Iterator_1405F28D0& tLast);
};
__forceinline void DestroyRange_1405F28D0(const Iterator_1405F28D0& tFirst, const Iterator_1405F28D0& tLast)
{
    Iterator_1405F28D0 itEnd = tLast;
    alignas(16) Iterator_1405F28D0 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 19)
            it.nIndex = 0;
    }
}
// How many places after the one the ring starts at.
__forceinline long long Offset_1405F28D0(unsigned long long n, unsigned long long nStart)
{
    return (n < nStart ? n + 19 : n) - nStart;
}
__forceinline long long OffsetFrom_1405F28D0(unsigned long long n, const unsigned long long& nHead)
{
    const unsigned long long nStart = nHead;
    if (n < nStart)
        n += 19;
    n -= nStart;
    return n;
}
__forceinline void CloseFront_1405F28D0(Ring_1405F28D0* pRing, const Iterator_1405F28D0& tFirst, const Iterator_1405F28D0& tLast)
{
    alignas(16) Iterator_1405F28D0 itLast = tLast;
    pRing->CloseGapFromFront(tFirst, itLast);
}
__forceinline void CloseBack_1405F28D0(Ring_1405F28D0* pRing, const Iterator_1405F28D0& tFirst, const Iterator_1405F28D0& tLast)
{
    alignas(16) Iterator_1405F28D0 itFirst = tFirst;
    pRing->CloseGapFromBack(itFirst, tLast);
}
struct Place_1405F28D0
{
    unsigned long long n;
};
// Erases the items from the first place up to the last: assigns the items of the shorter side over them and destroys what is
// left at that end. Returns the place after the erased ones.
// 0x00000001405F28D0
Iterator_1405F28D0 Ring_1405F28D0::Erase(const Iterator_1405F28D0& tFirst, const Iterator_1405F28D0& tLast)
{
    const unsigned long long nFirst = tFirst.nIndex;
    const unsigned long long nLast = tLast.nIndex;
    if (nFirst == nLast)
        return Make(nFirst);
    const long long nBefore = Offset_1405F28D0(tFirst.nIndex, tFirst.pRing->nHead);
    const long long nAfter = OffsetFrom_1405F28D0(nTail, nHead) - OffsetFrom_1405F28D0(tLast.nIndex, tLast.pRing->nHead);
    if (nBefore < nAfter)
    {
        unsigned long long nTo = nLast;
        unsigned long long nFrom = nFirst;
        const unsigned long long nEnd = nHead;
        while (nEnd != nFrom)
        {
            nFrom = Previous(nFrom);
            Item_1405F28D0* const pFrom = At(nFrom);
            nTo = Previous(nTo);
            sub_00000001405EE790(reinterpret_cast<Record_1405EE790*>(At(nTo)), reinterpret_cast<Record_1405EE790*>(pFrom));
        }
        for (unsigned long long n = nHead; n != nTo; n = Next(n))
            sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(At(n)));
        CloseFront_1405F28D0(this, Make(nHead), Make(nTo));
        return Place(nLast);
    }
    const Iterator_1405F28D0 itFirst = Make(nFirst);
    Iterator_1405F28D0 itNext = itFirst;
    Place_1405F28D0 tTo = {itNext.nIndex};
    unsigned long long nFrom = nLast;
    const unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        sub_00000001405EE790(reinterpret_cast<Record_1405EE790*>(At(tTo.n)), reinterpret_cast<Record_1405EE790*>(At(nFrom)));
        tTo.n = Next(tTo.n);
        nFrom = Next(nFrom);
    }
    const unsigned long long nTo = tTo.n;
    DestroyRange_1405F28D0(Make(nTo), Make(nTail));
    const Iterator_1405F28D0 itTo = Make(nTo);
    CloseBack_1405F28D0(this, itTo, Make(nTail));
    return Place(itFirst.nIndex);
}
