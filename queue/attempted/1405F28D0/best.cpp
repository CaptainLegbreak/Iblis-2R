struct Record_1405EE790;
Record_1405EE790* sub_00000001405EE790(Record_1405EE790* pThis, Record_1405EE790* pRight);   // 0x00000001405EE790
struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Record_1405F28D0
{
    char aData[0x2E8];

    Record_1405F28D0& operator=(Record_1405F28D0&& tOther)
    {
        sub_00000001405EE790(reinterpret_cast<Record_1405EE790*>(this), reinterpret_cast<Record_1405EE790*>(&tOther));
        return *this;
    }
};

struct Ring_1405F28D0;

struct Iterator_1405F28D0
{
    Ring_1405F28D0* pRing;                 // 0x00
    unsigned long long nIndex;              // 0x08

    Iterator_1405F28D0(Ring_1405F28D0* pOwner, unsigned long long n) : pRing(pOwner), nIndex(n) {}
    Record_1405F28D0& operator*() const;
    Iterator_1405F28D0& operator++();
    Iterator_1405F28D0& operator--();
    unsigned long long Position() const;
    long long operator-(const Iterator_1405F28D0& tOther) const { return (long long)(Position() - tOther.Position()); }
    bool operator!=(const Iterator_1405F28D0& tOther) const { return nIndex != tOther.nIndex; }
    bool operator==(const Iterator_1405F28D0& tOther) const { return nIndex == tOther.nIndex; }
};

struct MutableIterator_1405F28D0 : Iterator_1405F28D0
{
    MutableIterator_1405F28D0(Ring_1405F28D0* pOwner, unsigned long long n) : Iterator_1405F28D0(pOwner, n) {}
};

void sub_00000001405F3770(Ring_1405F28D0* pRing, Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast);   // 0x00000001405F3770
void sub_00000001405F3930(Ring_1405F28D0* pRing, Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast);   // 0x00000001405F3930

// Fixed ring of records: one slot stays empty, so nHead == nTail means that it holds nothing.
struct Ring_1405F28D0
{
    enum { SLOTS = 19 };

    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Record_1405F28D0 aRecords[SLOTS];      // 0x10

    Iterator_1405F28D0 Begin() { return Iterator_1405F28D0(this, nHead); }
    Iterator_1405F28D0 End() { return Iterator_1405F28D0(this, nTail); }
    unsigned long long Move(unsigned long long nFrom, unsigned long long nEnd, unsigned long long nTo)
    {
        for (; nFrom != nEnd; nTo = Next(nTo), nFrom = Next(nFrom))
            aRecords[nTo] = static_cast<Record_1405F28D0&&>(aRecords[nFrom]);
        return nTo;
    }
    unsigned long long MoveBackward(unsigned long long nBegin, unsigned long long nFrom, unsigned long long nTo)
    {
        while (nBegin != nFrom)
        {
            nFrom = Previous(nFrom);
            Record_1405F28D0& tFrom = aRecords[nFrom];
            nTo = Previous(nTo);
            aRecords[nTo] = static_cast<Record_1405F28D0&&>(tFrom);
        }
        return nTo;
    }
    static unsigned long long Next(unsigned long long n) { return n == SLOTS - 1 ? 0 : n + 1; }
    static unsigned long long Previous(unsigned long long n) { if (n-- == 0) n = SLOTS - 1; return n; }
    void EraseFront(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast) { sub_00000001405F3770(this, tFirst, tLast); }
    void EraseBack(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast) { sub_00000001405F3930(this, tFirst, tLast); }
    MutableIterator_1405F28D0 At(unsigned long long n) { return MutableIterator_1405F28D0(this, n); }
    void Destroy(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast);
    MutableIterator_1405F28D0 sub_00000001405F28D0(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast);
};

inline Record_1405F28D0& Iterator_1405F28D0::operator*() const { return pRing->aRecords[nIndex]; }
inline Iterator_1405F28D0& Iterator_1405F28D0::operator++()
{
    if (++nIndex == Ring_1405F28D0::SLOTS)
        nIndex = 0;
    return *this;
}
inline Iterator_1405F28D0& Iterator_1405F28D0::operator--()
{
    if (nIndex-- == 0)
        nIndex = Ring_1405F28D0::SLOTS - 1;
    return *this;
}
inline unsigned long long Iterator_1405F28D0::Position() const
{
    return (nIndex < pRing->nHead ? nIndex + Ring_1405F28D0::SLOTS : nIndex) - pRing->nHead;
}
inline void Ring_1405F28D0::Destroy(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast)
{
    for (; tFirst != tLast; ++tFirst)
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(&*tFirst));
}

// Removes the records from tFirst up to tLast by moving the shorter side over the gap, then drops the slots left over
// at that end. Returns where the record after the gap now is.
// 0x00000001405F28D0
MutableIterator_1405F28D0 Ring_1405F28D0::sub_00000001405F28D0(Iterator_1405F28D0 tFirst, Iterator_1405F28D0 tLast)
{
    if (tFirst == tLast)
        return MutableIterator_1405F28D0(this, tFirst.nIndex);
    if (tFirst - Begin() < End() - tLast)
    {
        const unsigned long long nTo = MoveBackward(nHead, tFirst.nIndex, tLast.nIndex);

        Destroy(Begin(), At(nTo));
        EraseFront(Begin(), At(nTo));
        return MutableIterator_1405F28D0(this, tLast.nIndex);
    }
    const unsigned long long nTo = Move(tLast.nIndex, nTail, tFirst.nIndex);

    Destroy(At(nTo), End());
    EraseBack(At(nTo), End());
    return MutableIterator_1405F28D0(this, tFirst.nIndex);
}
