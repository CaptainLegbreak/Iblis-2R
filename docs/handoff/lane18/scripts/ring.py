import sys
T='''struct Record_14065E150;
Record_14065E150* sub_000000014065E150(Record_14065E150* pThis, Record_14065E150* pRight);   // 0x000000014065E150
struct Object_1406587F0;
void sub_00000001406587F0(Object_1406587F0* pObject);   // 0x00000001406587F0

struct Record_@VA@
{
    char aData[0x2E8];

    Record_@VA@& operator=(Record_@VA@&& tOther)
    {
        sub_000000014065E150(reinterpret_cast<Record_14065E150*>(this), reinterpret_cast<Record_14065E150*>(&tOther));
        return *this;
    }
};

struct Ring_@VA@;

struct Iterator_@VA@
{
    Ring_@VA@* pRing;                 // 0x00
    unsigned long long nIndex;              // 0x08

    Iterator_@VA@(Ring_@VA@* pOwner, unsigned long long n) : pRing(pOwner), nIndex(n) {}
    Record_@VA@& operator*() const;
    Iterator_@VA@& operator++();
    Iterator_@VA@& operator--();
    unsigned long long Position() const;
    long long operator-(const Iterator_@VA@& tOther) const { return (long long)(Position() - tOther.Position()); }
    bool operator!=(const Iterator_@VA@& tOther) const { return nIndex != tOther.nIndex; }
    bool operator==(const Iterator_@VA@& tOther) const { return nIndex == tOther.nIndex; }
};

void sub_@F1@(Ring_@VA@* pRing, Iterator_@VA@ tFirst, Iterator_@VA@ tLast);   // 0x@F1@
void sub_@F2@(Ring_@VA@* pRing, Iterator_@VA@ tFirst, Iterator_@VA@ tLast);   // 0x@F2@

// Fixed ring of records: one slot stays empty, so nHead == nTail means that it holds nothing.
struct Ring_@VA@
{
    enum { SLOTS = @N@ };

    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Record_@VA@ aRecords[SLOTS];      // 0x10

    Iterator_@VA@ Begin() { return Iterator_@VA@(this, nHead); }
    Iterator_@VA@ End() { return Iterator_@VA@(this, nTail); }
    void Destroy(Iterator_@VA@ tFirst, Iterator_@VA@ tLast);
    Iterator_@VA@ sub_@VAF@(Iterator_@VA@ tFirst, Iterator_@VA@ tLast);
};

inline Record_@VA@& Iterator_@VA@::operator*() const { return pRing->aRecords[nIndex]; }
inline Iterator_@VA@& Iterator_@VA@::operator++()
{
    @INC@
    return *this;
}
inline Iterator_@VA@& Iterator_@VA@::operator--()
{
    if (nIndex-- == 0)
        nIndex = Ring_@VA@::SLOTS - 1;
    return *this;
}
inline unsigned long long Iterator_@VA@::Position() const
{
    return (nIndex >= pRing->nHead ? nIndex : nIndex + Ring_@VA@::SLOTS) - pRing->nHead;
}
inline void Ring_@VA@::Destroy(Iterator_@VA@ tFirst, Iterator_@VA@ tLast)
{
    for (; tFirst != tLast; ++tFirst)
        sub_00000001406587F0(reinterpret_cast<Object_1406587F0*>(&*tFirst));
}

// Removes the records from tFirst up to tLast by moving the shorter side over the gap, then drops the slots left over
// at that end. Returns where the record after the gap now is.
// 0x@VAF@
Iterator_@VA@ Ring_@VA@::sub_@VAF@(Iterator_@VA@ tFirst, Iterator_@VA@ tLast)
{
    if (tFirst == tLast)
        return Iterator_@VA@(this, tFirst.nIndex);
    if (tFirst - Begin() < End() - tLast)
    {
        Iterator_@VA@ tTo = tLast;
        Iterator_@VA@ tBegin = Begin();
        while (tBegin != tFirst)
        {
            --tFirst;
            --tTo;
            *tTo = static_cast<Record_@VA@&&>(*tFirst);
        }
        Destroy(Begin(), tTo);
        sub_@F1@(this, Begin(), tTo);
        return Iterator_@VA@(this, tLast.nIndex);
    }
    Iterator_@VA@ tTo = tFirst;
    for (Iterator_@VA@ tEnd = End(); tLast != tEnd; ++tLast, ++tTo)
        *tTo = static_cast<Record_@VA@&&>(*tLast);
    Destroy(tTo, End());
    sub_@F2@(this, tTo, End());
    return Iterator_@VA@(this, tFirst.nIndex);
}
'''
def gen(va,n,f1,f2,inc='nIndex = nIndex == Ring_@VA@::SLOTS - 1 ? 0 : nIndex + 1;',t=T):
    return t.replace('@INC@',inc).replace('@VAF@','%016X'%int(va,16)).replace('@VA@',va).replace('@N@',str(n)).replace('@F1@','%016X'%int(f1,16)).replace('@F2@','%016X'%int(f2,16))
