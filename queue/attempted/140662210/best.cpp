struct Record_14065E150;
Record_14065E150* sub_000000014065E150(Record_14065E150* pThis, Record_14065E150* pRight);   // 0x000000014065E150
struct Object_1406587F0;
void sub_00000001406587F0(Object_1406587F0* pObject);   // 0x00000001406587F0

struct Record_140662210
{
    char aData[0x2E8];

    Record_140662210& operator=(Record_140662210&& tOther)
    {
        sub_000000014065E150(reinterpret_cast<Record_14065E150*>(this), reinterpret_cast<Record_14065E150*>(&tOther));
        return *this;
    }
};

struct Ring_140662210;

struct Iterator_140662210
{
    Ring_140662210* pRing;                 // 0x00
    unsigned long long nIndex;              // 0x08

    Iterator_140662210(Ring_140662210* pOwner, unsigned long long n) : pRing(pOwner), nIndex(n) {}
    Record_140662210& operator*() const;
    Iterator_140662210& operator++();
    Iterator_140662210& operator--();
    unsigned long long Position() const;
    long long operator-(const Iterator_140662210& tOther) const { return (long long)(Position() - tOther.Position()); }
    bool operator!=(const Iterator_140662210& tOther) const { return nIndex != tOther.nIndex; }
    bool operator==(const Iterator_140662210& tOther) const { return nIndex == tOther.nIndex; }
};

struct MutableIterator_140662210 : Iterator_140662210
{
    MutableIterator_140662210(Ring_140662210* pOwner, unsigned long long n) : Iterator_140662210(pOwner, n) {}
};

void sub_00000001406630B0(Ring_140662210* pRing, Iterator_140662210 tFirst, Iterator_140662210 tLast);   // 0x00000001406630B0
void sub_0000000140663270(Ring_140662210* pRing, Iterator_140662210 tFirst, Iterator_140662210 tLast);   // 0x0000000140663270

// Fixed ring of records: one slot stays empty, so nHead == nTail means that it holds nothing.
struct Ring_140662210
{
    enum { SLOTS = 19 };

    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Record_140662210 aRecords[SLOTS];      // 0x10

    Iterator_140662210 Begin() { return Iterator_140662210(this, nHead); }
    Iterator_140662210 End() { return Iterator_140662210(this, nTail); }
    unsigned long long Move(unsigned long long nFrom, unsigned long long nEnd, unsigned long long nTo)
    {
        for (; nFrom != nEnd; nTo = Next(nTo), nFrom = Next(nFrom))
            aRecords[nTo] = static_cast<Record_140662210&&>(aRecords[nFrom]);
        return nTo;
    }
    unsigned long long MoveBackward(unsigned long long nBegin, unsigned long long nFrom, unsigned long long nTo)
    {
        while (nBegin != nFrom)
        {
            nFrom = Previous(nFrom);
            Record_140662210& tFrom = aRecords[nFrom];
            nTo = Previous(nTo);
            aRecords[nTo] = static_cast<Record_140662210&&>(tFrom);
        }
        return nTo;
    }
    static unsigned long long Next(unsigned long long n) { return n == SLOTS - 1 ? 0 : n + 1; }
    static unsigned long long Previous(unsigned long long n) { if (n-- == 0) n = SLOTS - 1; return n; }
    void EraseFront(Iterator_140662210 tFirst, Iterator_140662210 tLast) { sub_00000001406630B0(this, tFirst, tLast); }
    void EraseBack(Iterator_140662210 tFirst, Iterator_140662210 tLast) { sub_0000000140663270(this, tFirst, tLast); }
    MutableIterator_140662210 At(unsigned long long n) { return MutableIterator_140662210(this, n); }
    void Destroy(Iterator_140662210 tFirst, Iterator_140662210 tLast);
    MutableIterator_140662210 sub_0000000140662210(Iterator_140662210 tFirst, Iterator_140662210 tLast);
};

inline Record_140662210& Iterator_140662210::operator*() const { return pRing->aRecords[nIndex]; }
inline Iterator_140662210& Iterator_140662210::operator++()
{
    if (++nIndex == Ring_140662210::SLOTS)
        nIndex = 0;
    return *this;
}
inline Iterator_140662210& Iterator_140662210::operator--()
{
    if (nIndex-- == 0)
        nIndex = Ring_140662210::SLOTS - 1;
    return *this;
}
inline unsigned long long Iterator_140662210::Position() const
{
    return (nIndex < pRing->nHead ? nIndex + Ring_140662210::SLOTS : nIndex) - pRing->nHead;
}
inline void Ring_140662210::Destroy(Iterator_140662210 tFirst, Iterator_140662210 tLast)
{
    for (; tFirst != tLast; ++tFirst)
        sub_00000001406587F0(reinterpret_cast<Object_1406587F0*>(&*tFirst));
}

// Removes the records from tFirst up to tLast by moving the shorter side over the gap, then drops the slots left over
// at that end. Returns where the record after the gap now is.
// 0x0000000140662210
MutableIterator_140662210 Ring_140662210::sub_0000000140662210(Iterator_140662210 tFirst, Iterator_140662210 tLast)
{
    if (tFirst == tLast)
        return MutableIterator_140662210(this, tFirst.nIndex);
    if (tFirst - Begin() < End() - tLast)
    {
        const unsigned long long nTo = MoveBackward(nHead, tFirst.nIndex, tLast.nIndex);

        Destroy(Begin(), At(nTo));
        EraseFront(Begin(), At(nTo));
        return MutableIterator_140662210(this, tLast.nIndex);
    }
    const unsigned long long nTo = Move(tLast.nIndex, nTail, tFirst.nIndex);

    Destroy(At(nTo), End());
    EraseBack(At(nTo), End());
    return MutableIterator_140662210(this, tFirst.nIndex);
}
