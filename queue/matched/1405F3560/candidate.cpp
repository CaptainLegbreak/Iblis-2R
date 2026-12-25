struct Record_1405EE4E0;
void sub_00000001405EE4E0(Record_1405EE4E0* pRecord, Record_1405EE4E0* pOther);   // 0x00000001405EE4E0
struct Record_1405EE790;
Record_1405EE790* sub_00000001405EE790(Record_1405EE790* pThis, Record_1405EE790* pRight);   // 0x00000001405EE790
struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F3560
{
    char aData[0x2E8];
};
struct Ring_1405F3560;
struct Iterator_1405F3560
{
    Ring_1405F3560* pRing;
    unsigned long long nIndex;

    __forceinline Item_1405F3560* Item() const;
    __forceinline Iterator_1405F3560& operator--();
};
// A ring of up to 18 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F3560
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F3560 aItems[19];           // 0x10

    __forceinline static unsigned long long Previous(unsigned long long n)
    {
        if (n-- == 0)
            n = 19 - 1;
        return n;
    }
    __forceinline Item_1405F3560* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_1405F3560 Make(unsigned long long n) { return Iterator_1405F3560{this, n}; }
    Iterator_1405F3560 MakeRoom(const Iterator_1405F3560& tFirst);
};
__forceinline Item_1405F3560* Iterator_1405F3560::Item() const { return pRing->At(nIndex); }
__forceinline Iterator_1405F3560& Iterator_1405F3560::operator--()
{
    if (nIndex-- == 0)
        nIndex = 19 - 1;
    return *this;
}
__forceinline void DestroyRange_1405F3560(const Iterator_1405F3560& tFirst, const Iterator_1405F3560& tLast)
{
    Iterator_1405F3560 itEnd = tLast;
    alignas(16) Iterator_1405F3560 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 19)
            it.nIndex = 0;
    }
}
// The index as if the ring didn't wrap, so that it is never before the ring's start.
__forceinline unsigned long long Unwrap_1405F3560(unsigned long long n, unsigned long long nStart) { return n < nStart ? n + 19 : n; }
// How many places after the one the ring starts at.
__forceinline unsigned long long Offset_1405F3560(const Ring_1405F3560* pRing, unsigned long long n)
{
    if (n < pRing->nHead)
        n += 19;
    return n - pRing->nHead;
}
// Assigns the items from the first place up to nFrom to the places before tTo, the last one first.
__forceinline Iterator_1405F3560 AssignBackward_1405F3560(Ring_1405F3560* pRing, unsigned long long nFirst, unsigned long long nFrom, const Iterator_1405F3560& tTo)
{
    alignas(16) Iterator_1405F3560 it = tTo;
    while (nFirst != nFrom)
    {
        nFrom = Ring_1405F3560::Previous(nFrom);
        Item_1405F3560* const pFrom = pRing->At(nFrom);
        --it;
        sub_00000001405EE790(reinterpret_cast<Record_1405EE790*>(it.Item()), reinterpret_cast<Record_1405EE790*>(pFrom));
    }
    const Iterator_1405F3560& tResult = it;
    return tResult;
}
// Makes room for one more item at a place, by moving that item and those after it one place on: the last is constructed at the
// end, the rest assigned. Then destroys the items left between the place and the first one moved.
// 0x00000001405F3560
Iterator_1405F3560 Ring_1405F3560::MakeRoom(const Iterator_1405F3560& tFirst)
{
    unsigned long long nFrom = nTail;
    const unsigned long long nFirst = tFirst.nIndex;
    Iterator_1405F3560 itTo = Make((Unwrap_1405F3560(nTail, nHead) + 19 + 1) % 19);
    while (nFrom != nFirst && itTo.nIndex != nTail)
    {
        --itTo;
        Item_1405F3560* const pTo = At(itTo.nIndex);
        nFrom = Previous(nFrom);
        sub_00000001405EE4E0(reinterpret_cast<Record_1405EE4E0*>(pTo), reinterpret_cast<Record_1405EE4E0*>(At(nFrom)));
    }
    alignas(16) const Iterator_1405F3560 itMoved = AssignBackward_1405F3560(this, nFirst, nFrom, itTo);
    const unsigned long long nOldTail = nTail;
    const unsigned long long nOldEnd = Unwrap_1405F3560(nOldTail, nHead);
    nTail = (nOldEnd + 1) % 19;
    const unsigned long long nOldCount = nOldEnd - nHead;
    Iterator_1405F3560 itStop = itMoved;
    if (nOldCount < Offset_1405F3560(itMoved.pRing, itMoved.nIndex))
        itStop.nIndex = nOldTail;
    DestroyRange_1405F3560(tFirst, itStop);
    return itMoved;
}
