struct Record_140BB3B20;
void sub_0000000140BB3B20(Record_140BB3B20* pRecord, Record_140BB3B20* pOther);   // 0x0000000140BB3B20
struct Settings_140BB3C90
{
    Settings_140BB3C90& operator=(Settings_140BB3C90&& tOther);   // 0x0000000140BB3C90
};
struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pObject);   // 0x0000000140B89DF0

struct Item_140BA0390
{
    char aData[0xF0];
};
struct Ring_140BA0390;
struct Iterator_140BA0390
{
    Ring_140BA0390* pRing;
    unsigned long long nIndex;

    __forceinline Item_140BA0390* Item() const;
    __forceinline Iterator_140BA0390& operator--();
};
// A ring of up to 16 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140BA0390
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140BA0390 aItems[17];           // 0x10

    __forceinline static unsigned long long Previous(unsigned long long n)
    {
        if (n-- == 0)
            n = 17 - 1;
        return n;
    }
    __forceinline Item_140BA0390* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140BA0390 Make(unsigned long long n) { return Iterator_140BA0390{this, n}; }
    Iterator_140BA0390 MakeRoom(const Iterator_140BA0390& tFirst);
};
__forceinline Item_140BA0390* Iterator_140BA0390::Item() const { return pRing->At(nIndex); }
__forceinline Iterator_140BA0390& Iterator_140BA0390::operator--()
{
    if (nIndex-- == 0)
        nIndex = 17 - 1;
    return *this;
}
__forceinline void DestroyRange_140BA0390(const Iterator_140BA0390& tFirst, const Iterator_140BA0390& tLast)
{
    Iterator_140BA0390 itEnd = tLast;
    alignas(16) Iterator_140BA0390 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B89DF0(reinterpret_cast<Object_140B89DF0*>(it.pRing->At(it.nIndex)));
        ++it.nIndex;
        if (it.nIndex == 17)
            it.nIndex = 0;
    }
}
// The index as if the ring didn't wrap, so that it is never before the ring's start.
__forceinline unsigned long long Unwrap_140BA0390(unsigned long long n, unsigned long long nStart) { return n < nStart ? n + 17 : n; }
// How many places after the one the ring starts at.
__forceinline unsigned long long Offset_140BA0390(const Ring_140BA0390* pRing, unsigned long long n)
{
    if (n < pRing->nHead)
        n += 17;
    return n - pRing->nHead;
}
// Assigns the items from the first place up to nFrom to the places before tTo, the last one first.
__forceinline Iterator_140BA0390 AssignBackward_140BA0390(Ring_140BA0390* pRing, unsigned long long nFirst, unsigned long long nFrom, const Iterator_140BA0390& tTo)
{
    alignas(16) Iterator_140BA0390 it = tTo;
    while (nFirst != nFrom)
    {
        nFrom = Ring_140BA0390::Previous(nFrom);
        Item_140BA0390* const pFrom = pRing->At(nFrom);
        --it;
        reinterpret_cast<Settings_140BB3C90*>(it.Item())->operator=(reinterpret_cast<Settings_140BB3C90&&>(*pFrom));
    }
    const Iterator_140BA0390& tResult = it;
    return tResult;
}
// Makes room for one more item at a place, by moving that item and those after it one place on: the last is constructed at the
// end, the rest assigned. Then destroys the items left between the place and the first one moved.
// 0x0000000140BA0390
Iterator_140BA0390 Ring_140BA0390::MakeRoom(const Iterator_140BA0390& tFirst)
{
    unsigned long long nFrom = nTail;
    const unsigned long long nFirst = tFirst.nIndex;
    Iterator_140BA0390 itTo = Make((Unwrap_140BA0390(nTail, nHead) + 17 + 1) % 17);
    while (nFrom != nFirst && itTo.nIndex != nTail)
    {
        --itTo;
        Item_140BA0390* const pTo = At(itTo.nIndex);
        nFrom = Previous(nFrom);
        sub_0000000140BB3B20(reinterpret_cast<Record_140BB3B20*>(pTo), reinterpret_cast<Record_140BB3B20*>(At(nFrom)));
    }
    alignas(16) const Iterator_140BA0390 itMoved = AssignBackward_140BA0390(this, nFirst, nFrom, itTo);
    const unsigned long long nOldTail = nTail;
    const unsigned long long nOldEnd = Unwrap_140BA0390(nOldTail, nHead);
    nTail = (nOldEnd + 1) % 17;
    const unsigned long long nOldCount = nOldEnd - nHead;
    Iterator_140BA0390 itStop = itMoved;
    if (nOldCount < Offset_140BA0390(itMoved.pRing, itMoved.nIndex))
        itStop.nIndex = nOldTail;
    DestroyRange_140BA0390(tFirst, itStop);
    return itMoved;
}
