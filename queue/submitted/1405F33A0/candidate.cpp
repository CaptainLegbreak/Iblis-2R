struct Record_1405EE4E0;
void sub_00000001405EE4E0(Record_1405EE4E0* pRecord, Record_1405EE4E0* pOther);   // 0x00000001405EE4E0
struct Record_1405EE790;
Record_1405EE790* sub_00000001405EE790(Record_1405EE790* pThis, Record_1405EE790* pRight);   // 0x00000001405EE790
struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F33A0
{
    char aData[0x2E8];
};
struct Ring_1405F33A0;
struct Iterator_1405F33A0
{
    Ring_1405F33A0* pRing;
    unsigned long long nIndex;
};
// A ring of up to 0x400 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F33A0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F33A0 aItems[0x401];           // 0x10

    __forceinline static unsigned long long Next(unsigned long long n) { return n == 0x401 - 1 ? 0 : n + 1; }
    __forceinline Item_1405F33A0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_1405F33A0 Make(unsigned long long n) { return Iterator_1405F33A0{this, n}; }
    void CloseGapFromBack(const Iterator_1405F33A0& tFirst, const Iterator_1405F33A0& tLast);
};
__forceinline void DestroyRange_1405F33A0(const Iterator_1405F33A0& tFirst, const Iterator_1405F33A0& tLast)
{
    Iterator_1405F33A0 itEnd = tLast;
    alignas(16) Iterator_1405F33A0 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 0x401)
            it.nIndex = 0;
    }
}
// Closes the gap that destroyed items leave, by moving the items after it down: the first are constructed in the gap, the rest
// assigned to items already moved. Then destroys what is left over at the end.
// 0x00000001405F33A0
void Ring_1405F33A0::CloseGapFromBack(const Iterator_1405F33A0& tFirst, const Iterator_1405F33A0& tLast)
{
    unsigned long long nTo = tFirst.nIndex;
    const unsigned long long nLast = tLast.nIndex;
    if (nTo == nLast)
        return;
    unsigned long long nFrom = nLast;
    unsigned long long nStop = nTail;
    while (nFrom != nStop && nTo != nLast)
    {
        sub_00000001405EE4E0(reinterpret_cast<Record_1405EE4E0*>(At(nTo)), reinterpret_cast<Record_1405EE4E0*>(At(nFrom)));
        nStop = nTail;
        nFrom = Next(nFrom);
        nTo = Next(nTo);
    }
    const unsigned long long nEnd = nTail;
    while (nFrom != nEnd)
    {
        sub_00000001405EE790(reinterpret_cast<Record_1405EE790*>(At(nTo)), reinterpret_cast<Record_1405EE790*>(At(nFrom)));
        nTo = Next(nTo);
        nFrom = Next(nFrom);
    }
    // What is left over starts at the later of the two, going by how many places each is after the ring's first item.
    const Iterator_1405F33A0 itStop = Make(nTail);
    const Iterator_1405F33A0 itTo = Make(nTo);
    const Iterator_1405F33A0& tMoved = itTo;
    unsigned long long nMoved = nTo;
    if (nMoved < nHead)
        nMoved += 0x401;
    nMoved -= nHead;
    unsigned long long nDestroyed = nLast;
    const unsigned long long nStart = tLast.pRing->nHead;
    if (nDestroyed < nStart)
        nDestroyed = nLast + 0x401;
    nDestroyed -= nStart;
    const Iterator_1405F33A0& tDestroyed = tLast;
    DestroyRange_1405F33A0(nMoved >= nDestroyed ? tMoved : tDestroyed, itStop);
    nTail = nTo;
    if (nHead == nTail)
    {
        nTail = 0;
        nHead = 0;
    }
}
