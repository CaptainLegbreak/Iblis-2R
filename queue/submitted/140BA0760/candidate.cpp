struct Record_140BB3B20;
void sub_0000000140BB3B20(Record_140BB3B20* pRecord, Record_140BB3B20* pOther);   // 0x0000000140BB3B20
struct Settings_140BB3C90
{
    Settings_140BB3C90& operator=(Settings_140BB3C90&& tOther);   // 0x0000000140BB3C90
};
struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pObject);   // 0x0000000140B89DF0

struct Item_140BA0760
{
    char aData[0xF0];
};
struct Ring_140BA0760;
struct Iterator_140BA0760
{
    Ring_140BA0760* pRing;
    unsigned long long nIndex;
};
// A ring of up to 16 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140BA0760
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140BA0760 aItems[17];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 17 - 1 ? 0 : n + 1; }
    __forceinline Item_140BA0760* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140BA0760 Make(unsigned long long n) { return Iterator_140BA0760{this, n}; }
    void CloseGapFromBack(const Iterator_140BA0760& tFirst, const Iterator_140BA0760& tLast);
};
__forceinline void DestroyRange_140BA0760(const Iterator_140BA0760& tFirst, const Iterator_140BA0760& tLast)
{
    Iterator_140BA0760 itEnd = tLast;
    alignas(16) Iterator_140BA0760 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B89DF0(reinterpret_cast<Object_140B89DF0*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 17)
            it.nIndex = 0;
    }
}
// Closes the gap that destroyed items leave, by moving the items after it down: the first are constructed in the gap, the rest
// assigned to items already moved. Then destroys what is left over at the end.
// 0x0000000140BA0760
void Ring_140BA0760::CloseGapFromBack(const Iterator_140BA0760& tFirst, const Iterator_140BA0760& tLast)
{
    unsigned long long nTo = tFirst.nIndex;
    const unsigned long long nLast = tLast.nIndex;
    if (nTo == nLast)
        return;
    unsigned long long nFrom = nLast;
    unsigned long long nStop = nTail;
    while (nFrom != nStop && nTo != nLast)
    {
        sub_0000000140BB3B20(reinterpret_cast<Record_140BB3B20*>(At(nTo)), reinterpret_cast<Record_140BB3B20*>(At(nFrom)));
        nStop = nTail;
        nFrom = Next(nFrom);
        nTo = Next(nTo);
    }
    const unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        reinterpret_cast<Settings_140BB3C90*>(At(nTo))->operator=(reinterpret_cast<Settings_140BB3C90&&>(*At(nFrom)));
        nTo = Next(nTo);
        nFrom = Next(nFrom);
    }
    // What is left over starts at the later of the two, going by how many places each is after the ring's first item.
    const Iterator_140BA0760 itStop = Make(nTail);
    const Iterator_140BA0760 itTo = Make(nTo);
    const Iterator_140BA0760& tMoved = itTo;
    unsigned long long nMoved = nTo;
    if (nMoved < nHead)
        nMoved += 17;
    nMoved -= nHead;
    unsigned long long nDestroyed = nLast;
    const unsigned long long nStart = tLast.pRing->nHead;
    if (nDestroyed < nStart)
        nDestroyed = nLast + 17;
    nDestroyed -= nStart;
    const Iterator_140BA0760& tDestroyed = tLast;
    DestroyRange_140BA0760(nMoved >= nDestroyed ? tMoved : tDestroyed, itStop);
    nTail = nTo;
    if (nHead == nTail)
    {
        nTail = 0;
        nHead = 0;
    }
}
