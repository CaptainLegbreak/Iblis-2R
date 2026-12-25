struct Record_140B96270;
void sub_0000000140B96270(Record_140B96270* pRecord, Record_140B96270* pOther);   // 0x0000000140B96270
struct Record_140B96360;
Record_140B96360* sub_0000000140B96360(Record_140B96360* pThis, Record_140B96360* pOther);   // 0x0000000140B96360
// iblis: differs the callers pass two arguments; the matched body's other three are never read
struct Object_140B99010;
void sub_0000000140B99010(Object_140B99010* pObject);   // 0x0000000140B99010

struct Item_140B9FDF0
{
    char aData[0xE8];
};
struct Ring_140B9FDF0;
struct Iterator_140B9FDF0
{
    Ring_140B9FDF0* pRing;
    unsigned long long nIndex;

    __forceinline Item_140B9FDF0* Item() const;
    __forceinline Iterator_140B9FDF0& operator--();
};
// A ring of up to 100 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140B9FDF0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140B9FDF0 aItems[101];           // 0x10

    __forceinline static unsigned long long Previous(unsigned long long n)
    {
        if (n-- == 0)
            n = 101 - 1;
        return n;
    }
    __forceinline Item_140B9FDF0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140B9FDF0 Make(unsigned long long n) { return Iterator_140B9FDF0{this, n}; }
    Iterator_140B9FDF0 MakeRoom(const Iterator_140B9FDF0& tFirst);
};
__forceinline Item_140B9FDF0* Iterator_140B9FDF0::Item() const { return pRing->At(nIndex); }
__forceinline Iterator_140B9FDF0& Iterator_140B9FDF0::operator--()
{
    if (nIndex-- == 0)
        nIndex = 101 - 1;
    return *this;
}
__forceinline void DestroyRange_140B9FDF0(const Iterator_140B9FDF0& tFirst, const Iterator_140B9FDF0& tLast)
{
    Iterator_140B9FDF0 itEnd = tLast;
    alignas(16) Iterator_140B9FDF0 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B99010(reinterpret_cast<Object_140B99010*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 101)
            it.nIndex = 0;
    }
}
// The index as if the ring didn't wrap, so that it is never before the ring's start.
__forceinline unsigned long long Unwrap_140B9FDF0(unsigned long long n, unsigned long long nStart) { return n < nStart ? n + 101 : n; }
// How many places after the one the ring starts at.
__forceinline unsigned long long Offset_140B9FDF0(const Ring_140B9FDF0* pRing, unsigned long long n)
{
    if (n < pRing->nHead)
        n += 101;
    return n - pRing->nHead;
}
// Assigns the items from the first place up to nFrom to the places before tTo, the last one first.
__forceinline Iterator_140B9FDF0 AssignBackward_140B9FDF0(Ring_140B9FDF0* pRing, unsigned long long nFirst, unsigned long long nFrom, const Iterator_140B9FDF0& tTo)
{
    alignas(16) Iterator_140B9FDF0 it = tTo;
    while (nFirst != nFrom)
    {
        nFrom = Ring_140B9FDF0::Previous(nFrom);
        Item_140B9FDF0* const pFrom = pRing->At(nFrom);
        --it;
        sub_0000000140B96360(reinterpret_cast<Record_140B96360*>(it.Item()), reinterpret_cast<Record_140B96360*>(pFrom));
    }
    const Iterator_140B9FDF0& tResult = it;
    return tResult;
}
// Makes room for one more item at a place, by moving that item and those after it one place on: the last is constructed at the
// end, the rest assigned. Then destroys the items left between the place and the first one moved.
// 0x0000000140B9FDF0
Iterator_140B9FDF0 Ring_140B9FDF0::MakeRoom(const Iterator_140B9FDF0& tFirst)
{
    unsigned long long nFrom = nTail;
    const unsigned long long nFirst = tFirst.nIndex;
    Iterator_140B9FDF0 itTo = Make((Unwrap_140B9FDF0(nTail, nHead) + 101 + 1) % 101);
    while (nFrom != nFirst && itTo.nIndex != nTail)
    {
        --itTo;
        Item_140B9FDF0* const pTo = At(itTo.nIndex);
        nFrom = Previous(nFrom);
        sub_0000000140B96270(reinterpret_cast<Record_140B96270*>(pTo), reinterpret_cast<Record_140B96270*>(At(nFrom)));
    }
    alignas(16) const Iterator_140B9FDF0 itMoved = AssignBackward_140B9FDF0(this, nFirst, nFrom, itTo);
    const unsigned long long nOldTail = nTail;
    const unsigned long long nOldEnd = Unwrap_140B9FDF0(nOldTail, nHead);
    nTail = (nOldEnd + 1) % 101;
    const unsigned long long nOldCount = nOldEnd - nHead;
    Iterator_140B9FDF0 itStop = itMoved;
    if (nOldCount < Offset_140B9FDF0(itMoved.pRing, itMoved.nIndex))
        itStop.nIndex = nOldTail;
    DestroyRange_140B9FDF0(tFirst, itStop);
    return itMoved;
}
