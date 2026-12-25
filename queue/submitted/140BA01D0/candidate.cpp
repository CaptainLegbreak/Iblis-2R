struct Record_140B96270;
void sub_0000000140B96270(Record_140B96270* pRecord, Record_140B96270* pOther);   // 0x0000000140B96270
struct Record_140B96360;
Record_140B96360* sub_0000000140B96360(Record_140B96360* pThis, Record_140B96360* pOther);   // 0x0000000140B96360
// iblis: differs the callers pass two arguments; the matched body's other three are never read
struct Object_140B99010;
void sub_0000000140B99010(Object_140B99010* pObject);   // 0x0000000140B99010

struct Item_140BA01D0
{
    char aData[0xE8];
};
struct Ring_140BA01D0;
struct Iterator_140BA01D0
{
    Ring_140BA01D0* pRing;
    unsigned long long nIndex;
};
// A ring of up to 100 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140BA01D0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140BA01D0 aItems[101];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 101 - 1 ? 0 : n + 1; }
    __forceinline Item_140BA01D0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140BA01D0 Make(unsigned long long n) { return Iterator_140BA01D0{this, n}; }
    void CloseGapFromBack(const Iterator_140BA01D0& tFirst, const Iterator_140BA01D0& tLast);
};
__forceinline void DestroyRange_140BA01D0(const Iterator_140BA01D0& tFirst, const Iterator_140BA01D0& tLast)
{
    Iterator_140BA01D0 itEnd = tLast;
    alignas(16) Iterator_140BA01D0 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B99010(reinterpret_cast<Object_140B99010*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 101)
            it.nIndex = 0;
    }
}
// Closes the gap that destroyed items leave, by moving the items after it down: the first are constructed in the gap, the rest
// assigned to items already moved. Then destroys what is left over at the end.
// 0x0000000140BA01D0
void Ring_140BA01D0::CloseGapFromBack(const Iterator_140BA01D0& tFirst, const Iterator_140BA01D0& tLast)
{
    unsigned long long nTo = tFirst.nIndex;
    const unsigned long long nLast = tLast.nIndex;
    if (nTo == nLast)
        return;
    unsigned long long nFrom = nLast;
    unsigned long long nStop = nTail;
    while (nFrom != nStop && nTo != nLast)
    {
        sub_0000000140B96270(reinterpret_cast<Record_140B96270*>(At(nTo)), reinterpret_cast<Record_140B96270*>(At(nFrom)));
        nStop = nTail;
        nFrom = Next(nFrom);
        nTo = Next(nTo);
    }
    const unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        sub_0000000140B96360(reinterpret_cast<Record_140B96360*>(At(nTo)), reinterpret_cast<Record_140B96360*>(At(nFrom)));
        nTo = Next(nTo);
        nFrom = Next(nFrom);
    }
    // What is left over starts at the later of the two, going by how many places each is after the ring's first item.
    const Iterator_140BA01D0 itStop = Make(nTail);
    const Iterator_140BA01D0 itTo = Make(nTo);
    const Iterator_140BA01D0& tMoved = itTo;
    unsigned long long nMoved = nTo;
    if (nMoved < nHead)
        nMoved += 101;
    nMoved -= nHead;
    unsigned long long nDestroyed = nLast;
    const unsigned long long nStart = tLast.pRing->nHead;
    if (nDestroyed < nStart)
        nDestroyed = nLast + 101;
    nDestroyed -= nStart;
    const Iterator_140BA01D0& tDestroyed = tLast;
    DestroyRange_140BA01D0(nMoved >= nDestroyed ? tMoved : tDestroyed, itStop);
    nTail = nTo;
    if (nHead == nTail)
    {
        nTail = 0;
        nHead = 0;
    }
}
